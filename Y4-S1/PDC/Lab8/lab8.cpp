#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <map>
#include <mutex>
#include <random>
#include <string>
#include <thread>
#include <vector>

using std::string;
using Clock = std::chrono::steady_clock;

struct Value {
    int version = 0;
    string data;
};

struct Replica {
    std::map<string, Value> store;
    std::mutex m;
    void apply(const string& k, const Value& v) {
        std::lock_guard<std::mutex> g(m);
        if (v.version > store[k].version) store[k] = v;
    }
    Value read(const string& k) {
        std::lock_guard<std::mutex> g(m);
        return store[k];
    }
};

Replica reps[3];
std::atomic<int> gver{0};
std::atomic<long> messages{0};
std::vector<std::thread> network;

int randomInt(int lo, int hi) {
    thread_local std::mt19937 rng(std::random_device{}());
    return std::uniform_int_distribution<int>(lo, hi)(rng);
}

void sleepMs(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

double msSince(Clock::time_point t) {
    return std::chrono::duration<double, std::milli>(Clock::now() - t).count();
}

template <class F>
void later(F f) {
    messages++;
    network.emplace_back([f] {
        sleepMs(randomInt(0, 50));
        f();
    });
}

void drain() {
    for (auto& t : network) t.join();
    network.clear();
}

Value clientWrite(int rep, const string& k, const string& d) {
    Value v;
    v.version = ++gver;
    v.data = d;
    reps[rep].apply(k, v);
    for (int o = 0; o < 3; o++)
        if (o != rep) later([=] { reps[o].apply(k, v); });
    return v;
}

void staleReads() {
    int stale = 0;
    for (int i = 0; i < 100; i++) {
        Value w = clientWrite(0, "s" + std::to_string(i), "v");
        if (reps[1].read("s" + std::to_string(i)).version < w.version) stale++;
    }
    drain();
    printf("Experiment 1: stale reads\n  stale: %d of 100\n\n", stale);
}

void monotonicReads(bool fix) {
    int anomalies = 0, retries = 0, highest = 0;
    double waited = 0;
    for (int i = 0; i < 200; i++) {
        clientWrite(randomInt(0, 2), "m", "v");
        for (int j = 0; j < 10; j++) {
            int rep = randomInt(0, 2);
            Value v = reps[rep].read("m");
            if (fix && v.version < highest) {
                auto t = Clock::now();
                while (v.version < highest) {
                    rep = (rep + 1) % 3;
                    v = reps[rep].read("m");
                    retries++;
                }
                waited += msSince(t);
            }
            if (v.version < highest) anomalies++;
            highest = std::max(highest, v.version);
        }
        sleepMs(2);
    }
    drain();
    printf("  %-11s anomalies: %4d of 2000, retries: %d, time waited: %.2f ms\n",
           fix ? "with fix" : "without fix", anomalies, retries, waited);
}

void readYourWrites(bool fix) {
    int violations = 0, retries = 0;
    double waited = 0;
    for (int i = 0; i < 200; i++) {
        string k = (fix ? "f" : "n") + std::to_string(i);
        int rep = randomInt(0, 2);
        Value w = clientWrite(rep, k, "v");
        rep = (rep + 1) % 3;
        Value v = reps[rep].read(k);
        if (fix && v.version < w.version) {
            auto t = Clock::now();
            while (v.version < w.version) {
                rep = (rep + 1) % 3;
                v = reps[rep].read(k);
                retries++;
            }
            waited += msSince(t);
        }
        if (v.version < w.version) violations++;
    }
    drain();
    printf("  %-11s violations: %3d of 200, retries: %d, time waited: %.2f ms\n",
           fix ? "with fix" : "without fix", violations, retries, waited);
}

struct Log {
    std::mutex m;
    std::map<int, int> hold;
    int next = 1;
    int held = 0;
    std::vector<int> entries;
};

void sequencing(bool useSequencer) {
    const int writes = 50;
    Log logs[3];
    std::atomic<int> sequencer{0};
    long before = messages;
    for (int id = 1; id <= writes; id++) {
        int seq = 0;
        if (useSequencer) {
            seq = ++sequencer;
            messages += 2;
        }
        for (auto& log : logs) {
            Log* l = &log;
            later([=] {
                std::lock_guard<std::mutex> g(l->m);
                if (!useSequencer) {
                    l->entries.push_back(id);
                    return;
                }
                if (seq != l->next) l->held++;
                l->hold[seq] = id;
                while (l->hold.count(l->next)) {
                    l->entries.push_back(l->hold[l->next]);
                    l->hold.erase(l->next);
                    l->next++;
                }
            });
        }
    }
    drain();
    bool same = logs[0].entries == logs[1].entries && logs[1].entries == logs[2].entries;
    printf("  %s\n", useSequencer ? "with sequencer" : "without sequencer");
    for (int r = 0; r < 3; r++) {
        printf("    replica %d first 10:", r);
        for (int i = 0; i < 10; i++) printf(" %2d", logs[r].entries[i]);
        printf("\n");
    }
    printf("    logs identical: %s, held back: %d, messages: %ld\n", same ? "yes" : "no",
           logs[0].held + logs[1].held + logs[2].held, messages - before);
}

int main() {
    staleReads();
    printf("Experiment 2: monotonic reads\n");
    monotonicReads(false);
    monotonicReads(true);
    printf("\nExperiment 3: read-your-writes\n");
    readYourWrites(false);
    readYourWrites(true);
    printf("\nExperiment 4: sequential consistency\n");
    sequencing(false);
    sequencing(true);
}
