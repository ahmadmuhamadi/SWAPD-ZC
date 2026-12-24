#include <atomic>
#include <chrono>
#include <cstdio>
#include <thread>
#include <vector>

#include "net.h"

int main() {
    const int clients = 50, ops = 200;
    std::atomic<int> ok{0}, bad{0};
    std::vector<std::thread> threads;
    auto start = std::chrono::steady_clock::now();
    for (int c = 0; c < clients; c++) {
        threads.emplace_back([&, c] {
            int fd = connectServer();
            if (fd < 0) {
                bad += ops * 2;
                return;
            }
            std::string reply;
            for (int i = 0; i < ops; i++) {
                std::string key = "k" + std::to_string(c) + "_" + std::to_string(i);
                std::string value = std::to_string(i);
                if (request(fd, "PUT " + key + " " + value, reply) && reply == "OK") ok++;
                else bad++;
                if (request(fd, "GET " + key, reply) && reply == value) ok++;
                else bad++;
            }
            close(fd);
        });
    }
    for (auto& t : threads) t.join();
    double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    printf("clients %d, requests %d, correct %d, failed %d, %.3f s, %.0f req/s\n", clients,
           clients * ops * 2, ok.load(), bad.load(), s, clients * ops * 2 / s);
}
