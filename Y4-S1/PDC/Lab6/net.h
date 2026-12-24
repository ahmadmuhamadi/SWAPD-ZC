#pragma once
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <string>

inline int connectServer() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
    if (connect(fd, (sockaddr*)&addr, sizeof addr) < 0) {
        close(fd);
        return -1;
    }
    return fd;
}

inline bool request(int fd, const std::string& cmd, std::string& reply) {
    std::string line = cmd + "\n";
    if (write(fd, line.data(), line.size()) < 0) return false;
    reply.clear();
    char c;
    while (read(fd, &c, 1) == 1) {
        if (c == '\n') return true;
        reply += c;
    }
    return false;
}
