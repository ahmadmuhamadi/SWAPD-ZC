#include <cmath>
#include <cstdio>
#include <map>
#include <vector>

const int M = 5, RING = 1 << M;
const std::vector<int> nodes = {1, 4, 9, 11, 14, 18, 20, 21, 28};
std::map<int, std::vector<int>> finger;
std::map<int, int> pred;

int successor(int k) {
    k %= RING;
    for (int id : nodes)
        if (id >= k) return id;
    return nodes[0];
}

bool inOpen(int x, int a, int b) {
    if (a < b) return x > a && x < b;
    return x > a || x < b;
}

bool inHalfOpen(int x, int a, int b) { return x == b || inOpen(x, a, b); }

int closestPrecedingFinger(int n, int k) {
    for (int i = M - 1; i >= 0; i--)
        if (inOpen(finger[n][i], n, k)) return finger[n][i];
    return n;
}

std::vector<int> lookup(int n, int k) {
    std::vector<int> path = {n};
    while (!inHalfOpen(k, pred[n], n)) {
        int next = closestPrecedingFinger(n, k);
        if (next == n) next = finger[n][0];
        n = next;
        path.push_back(n);
    }
    return path;
}

int main() {
    for (size_t j = 0; j < nodes.size(); j++) {
        int n = nodes[j];
        pred[n] = nodes[(j + nodes.size() - 1) % nodes.size()];
        for (int i = 0; i < M; i++) finger[n].push_back(successor((n + (1 << i)) % RING));
    }
    printf("finger tables\n");
    for (int n : nodes) {
        printf("node %2d:", n);
        for (int f : finger[n]) printf(" %2d", f);
        printf("\n");
    }
    printf("\nlookup(3) from node 9:");
    for (int v : lookup(9, 3)) printf(" %d", v);
    printf("\n\nhops (rows: key, columns: start node)\nkey");
    for (int n : nodes) printf(" %3d", n);
    printf("\n");
    int worst = 0, total = 0;
    for (int k = 0; k < RING; k++) {
        printf("%3d", k);
        for (int n : nodes) {
            int hops = lookup(n, k).size() - 1;
            worst = hops > worst ? hops : worst;
            total += hops;
            printf(" %3d", hops);
        }
        printf("\n");
    }
    printf("\nmax hops %d, average %.2f, log2(%zu) = %.2f\n", worst,
           (double)total / (RING * nodes.size()), nodes.size(), std::log2(nodes.size()));
}
