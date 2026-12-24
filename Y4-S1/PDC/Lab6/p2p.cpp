#include <algorithm>
#include <cstdio>
#include <random>
#include <vector>

const int N = 1000, DEGREE = 5, COPIES = 10, STARTS = 200, TTL = 10;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? std::stoul(argv[1]) : 1;
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> any(0, N - 1);
    std::vector<std::vector<int>> nb(N);

    auto link = [&](int a, int b) {
        if (a == b || std::count(nb[a].begin(), nb[a].end(), b)) return false;
        nb[a].push_back(b);
        nb[b].push_back(a);
        return true;
    };

    for (int i = 1; i < N; i++) link(i, rng() % i);
    for (int edges = N - 1; edges < N * DEGREE / 2;)
        if (link(any(rng), any(rng))) edges++;

    std::vector<bool> has(N, false);
    for (int placed = 0; placed < COPIES;) {
        int u = any(rng);
        if (!has[u]) {
            has[u] = true;
            placed++;
        }
    }

    long long floodMsgs = 0, floodHops = 0, walkSteps = 0;
    int found = 0;
    for (int s = 0; s < STARTS; s++) {
        int start = any(rng);

        std::vector<bool> visited(N, false);
        std::vector<int> level = {start};
        visited[start] = true;
        bool hit = false;
        for (int hop = 0; hop <= TTL && !hit && !level.empty(); hop++) {
            for (int u : level)
                if (has[u]) hit = true;
            if (hit) {
                floodHops += hop;
                found++;
                break;
            }
            std::vector<int> next;
            for (int u : level)
                for (int w : nb[u]) {
                    floodMsgs++;
                    if (!visited[w]) {
                        visited[w] = true;
                        next.push_back(w);
                    }
                }
            level = next;
        }

        int cur = start;
        while (!has[cur]) {
            cur = nb[cur][rng() % nb[cur].size()];
            walkSteps++;
        }
    }

    printf("seed %u, %d nodes, average degree %d, item on %d nodes, %d starts\n", seed, N,
           DEGREE, COPIES, STARTS);
    printf("flooding:    found %d/%d, avg hops %.2f, avg messages %.1f\n", found, STARTS,
           (double)floodHops / found, (double)floodMsgs / STARTS);
    printf("random walk: avg steps %.1f, avg messages %.1f, N/r = %d\n",
           (double)walkSteps / STARTS, (double)walkSteps / STARTS, N / COPIES);
}
