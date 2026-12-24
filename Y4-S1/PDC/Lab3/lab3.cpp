#include <omp.h>

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <functional>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

const int W = 2000;
const int H = 2000;
const int MAX_ITER = 2000;

std::vector<int> image(W * H);

long long computeRow(int y) {
    long long work = 0;
    double ci = -1.5 + 3.0 * y / H;
    for (int x = 0; x < W; x++) {
        double cr = -2.0 + 3.0 * x / W;
        double zr = 0, zi = 0;
        int it = 0;
        while (zr * zr + zi * zi < 4.0 && it < MAX_ITER) {
            double t = zr * zr - zi * zi + cr;
            zi = 2 * zr * zi + ci;
            zr = t;
            it++;
        }
        image[y * W + x] = it;
        work += it;
    }
    return work;
}

class ThreadPool {
    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;
    std::mutex m;
    std::condition_variable cv;
    bool stop = false;

public:
    explicit ThreadPool(int n) {
        for (int i = 0; i < n; i++) {
            workers.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(m);
                        cv.wait(lock, [this] { return stop || !tasks.empty(); });
                        if (stop && tasks.empty()) return;
                        task = std::move(tasks.front());
                        tasks.pop();
                    }
                    task();
                }
            });
        }
    }

    void submit(std::function<void()> f) {
        {
            std::lock_guard<std::mutex> lock(m);
            tasks.push(std::move(f));
        }
        cv.notify_one();
    }

    ~ThreadPool() {
        {
            std::lock_guard<std::mutex> lock(m);
            stop = true;
        }
        cv.notify_all();
        for (auto& t : workers) t.join();
    }
};

using Clock = std::chrono::steady_clock;

double msSince(Clock::time_point t0) {
    return std::chrono::duration<double, std::milli>(Clock::now() - t0).count();
}

void printPerThread(const char* label, const std::vector<long long>& rows,
                    const std::vector<long long>& iters) {
    long long maxI = 0, minI = iters[0], total = 0;
    for (long long v : iters) {
        if (v > maxI) maxI = v;
        if (v < minI) minI = v;
        total += v;
    }
    double avg = (double)total / iters.size();
    printf("\n  %s\n", label);
    printf("  %-8s %-8s %-16s %s\n", "thread", "rows", "iterations", "% of total");
    for (size_t t = 0; t < iters.size(); t++)
        printf("  %-8zu %-8lld %-16lld %5.1f%%\n", t, rows[t], iters[t],
               100.0 * iters[t] / total);
    printf("  max/avg = %.2f   max/min = %.2f\n", maxI / avg,
           minI ? (double)maxI / minI : 0.0);
}

void task1() {
    printf("=== Task 1: time of each schedule ===\n");

    double t;

    auto t0 = Clock::now();
    for (int y = 0; y < H; y++) computeRow(y);
    double serial = msSince(t0);
    printf("  %-14s %9.1f ms\n", "serial", serial);

    auto report = [&](const char* name, double ms) {
        printf("  %-14s %9.1f ms   speedup %.2fx\n", name, ms, serial / ms);
    };

    t0 = Clock::now();
#pragma omp parallel for schedule(static)
    for (int y = 0; y < H; y++) computeRow(y);
    t = msSince(t0);
    report("static", t);

    t0 = Clock::now();
#pragma omp parallel for schedule(static, 16)
    for (int y = 0; y < H; y++) computeRow(y);
    t = msSince(t0);
    report("static,16", t);

    t0 = Clock::now();
#pragma omp parallel for schedule(dynamic, 1)
    for (int y = 0; y < H; y++) computeRow(y);
    t = msSince(t0);
    report("dynamic,1", t);

    t0 = Clock::now();
#pragma omp parallel for schedule(dynamic, 16)
    for (int y = 0; y < H; y++) computeRow(y);
    t = msSince(t0);
    report("dynamic,16", t);

    t0 = Clock::now();
#pragma omp parallel for schedule(guided)
    for (int y = 0; y < H; y++) computeRow(y);
    t = msSince(t0);
    report("guided", t);
}

void task2() {
    printf("\n=== Task 2: iterations per thread ===\n");
    int n = omp_get_max_threads();

    std::vector<long long> rows(n), iters(n);
#pragma omp parallel for schedule(static)
    for (int y = 0; y < H; y++) {
        int id = omp_get_thread_num();
        iters[id] += computeRow(y);
        rows[id]++;
    }
    printPerThread("schedule(static)", rows, iters);

    std::fill(rows.begin(), rows.end(), 0);
    std::fill(iters.begin(), iters.end(), 0);
#pragma omp parallel for schedule(dynamic, 1)
    for (int y = 0; y < H; y++) {
        int id = omp_get_thread_num();
        iters[id] += computeRow(y);
        rows[id]++;
    }
    printPerThread("schedule(dynamic,1)", rows, iters);
}

void task3() {
    printf("\n=== Task 3: thread pool granularity ===\n");
    int n = omp_get_max_threads();

    for (int grain : {1, 16, 100}) {
        int numTasks = (H + grain - 1) / grain;
        auto t0 = Clock::now();
        {
            ThreadPool pool(n);
            for (int start = 0; start < H; start += grain) {
                int end = std::min(start + grain, H);
                pool.submit([start, end] {
                    for (int y = start; y < end; y++) computeRow(y);
                });
            }
        }
        printf("  grain %-4d rows  %5d tasks  %9.1f ms\n", grain, numTasks,
               msSince(t0));
    }
}

int main() {
    printf("Image %dx%d, MAX_ITER %d, threads %d\n\n", W, H, MAX_ITER,
           omp_get_max_threads());
    task1();
    task2();
    task3();
    return 0;
}
