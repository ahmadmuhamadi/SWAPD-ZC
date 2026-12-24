#pragma once
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdint>
#include <stdexcept>
#include <string>

enum Proc : uint32_t { PROC_ADD = 1, PROC_GREET = 2 };

struct RpcError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

inline bool readn(int fd, void* p, size_t n) {
    char* c = static_cast<char*>(p);
    while (n > 0) {
        ssize_t r = read(fd, c, n);
        if (r <= 0) return false;
        c += r;
        n -= r;
    }
    return true;
}

inline bool writen(int fd, const void* p, size_t n) {
    const char* c = static_cast<const char*>(p);
    while (n > 0) {
        ssize_t r = send(fd, c, n, MSG_NOSIGNAL);
        if (r <= 0) return false;
        c += r;
        n -= r;
    }
    return true;
}

inline bool put32(int fd, uint32_t v) {
    v = htonl(v);
    return writen(fd, &v, 4);
}

inline bool get32(int fd, uint32_t& v) {
    if (!readn(fd, &v, 4)) return false;
    v = ntohl(v);
    return true;
}

inline bool putString(int fd, const std::string& s) {
    return put32(fd, s.size()) && writen(fd, s.data(), s.size());
}

inline bool getString(int fd, std::string& s) {
    uint32_t n;
    if (!get32(fd, n) || n > 1 << 20) return false;
    s.resize(n);
    return readn(fd, s.data(), n);
}
