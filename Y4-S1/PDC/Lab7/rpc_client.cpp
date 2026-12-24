#include <sys/time.h>

#include <cerrno>
#include <cstdio>
#include <cstdlib>

#include "rpc.h"

int rpcConnect(const char* host, int timeout) {
    addrinfo hints{}, *res;
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, "6000", &hints, &res) != 0) throw RpcError("unknown host");
    int fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    timeval tv{timeout, 0};
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
    int rc = connect(fd, res->ai_addr, res->ai_addrlen);
    freeaddrinfo(res);
    if (rc < 0) throw RpcError("cannot connect");
    return fd;
}

[[noreturn]] void fail() {
    if (errno == EAGAIN || errno == EWOULDBLOCK) throw RpcError("timeout waiting for reply");
    throw RpcError("connection closed, no reply");
}

int rpc_add(int fd, int a, int b) {
    put32(fd, PROC_ADD);
    put32(fd, a);
    put32(fd, b);
    uint32_t r;
    errno = 0;
    if (!get32(fd, r)) fail();
    return (int32_t)r;
}

std::string rpc_greet(int fd, const std::string& name) {
    put32(fd, PROC_GREET);
    putString(fd, name);
    std::string r;
    errno = 0;
    if (!getString(fd, r)) fail();
    return r;
}

int main(int argc, char** argv) {
    const char* host = argc > 1 ? argv[1] : "127.0.0.1";
    int timeout = argc > 2 ? atoi(argv[2]) : 3;
    try {
        int fd = rpcConnect(host, timeout);
        printf("add(2, 3) = %d\n", rpc_add(fd, 2, 3));
        printf("add(-10, 4) = %d\n", rpc_add(fd, -10, 4));
        printf("greet = %s\n", rpc_greet(fd, "world").c_str());
        close(fd);
    } catch (const RpcError& e) {
        printf("RpcError: %s\n", e.what());
        return 1;
    }
}
