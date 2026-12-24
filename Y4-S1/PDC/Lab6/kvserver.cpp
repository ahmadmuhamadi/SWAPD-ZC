#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <csignal>
#include <cstdio>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>

std::map<std::string, std::string> store;
std::mutex mu;

std::string execute(const std::string& line) {
    std::istringstream in(line);
    std::string cmd, k, v;
    in >> cmd >> k >> v;
#ifndef NO_MUTEX
    std::lock_guard<std::mutex> lock(mu);
#endif
    if (cmd == "PUT") {
        store[k] = v;
        return "OK";
    }
    if (cmd == "GET") {
        auto it = store.find(k);
        return it == store.end() ? "NOT_FOUND" : it->second;
    }
    if (cmd == "DELETE") {
        store.erase(k);
        return "OK";
    }
    return "ERROR unknown command";
}

void handle(int fd) {
    std::string pending;
    char buf[1024];
    ssize_t n;
    while ((n = read(fd, buf, sizeof buf)) > 0) {
        pending.append(buf, n);
        size_t pos;
        while ((pos = pending.find('\n')) != std::string::npos) {
            std::string reply = execute(pending.substr(0, pos)) + "\n";
            pending.erase(0, pos + 1);
            if (write(fd, reply.data(), reply.size()) < 0) break;
        }
    }
    close(fd);
}

int main() {
    signal(SIGPIPE, SIG_IGN);
    int server = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(5000);
    if (bind(server, (sockaddr*)&addr, sizeof addr) < 0 || listen(server, 128) < 0) {
        perror("kvserver");
        return 1;
    }
    puts("listening on 127.0.0.1:5000");
    fflush(stdout);
    while (true) {
        int fd = accept(server, nullptr, nullptr);
        if (fd >= 0) std::thread(handle, fd).detach();
    }
}
