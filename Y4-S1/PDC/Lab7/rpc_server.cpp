#include <netinet/in.h>

#include <cstdio>
#include <cstdlib>
#include <thread>

#include "rpc.h"

int add(int a, int b) { return a + b; }

void serve(int fd, int delay) {
    uint32_t proc;
    while (get32(fd, proc)) {
        if (proc == PROC_ADD) {
            uint32_t a, b;
            if (!get32(fd, a) || !get32(fd, b)) break;
            printf("add(%d, %d)\n", (int32_t)a, (int32_t)b);
            sleep(delay);
            put32(fd, add(a, b));
        } else if (proc == PROC_GREET) {
            std::string name;
            if (!getString(fd, name)) break;
            printf("greet(%s)\n", name.c_str());
            sleep(delay);
            putString(fd, "hello " + name);
        } else {
            break;
        }
    }
    close(fd);
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IOLBF, 0);
    int delay = argc > 1 ? atoi(argv[1]) : 0;
    int server = socket(AF_INET, SOCK_STREAM, 0);
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(6000);
    if (bind(server, (sockaddr*)&addr, sizeof addr) < 0 || listen(server, 16) < 0) {
        perror("rpc_server");
        return 1;
    }
    printf("rpc server on port 6000, delay %d s\n", delay);
    while (true) {
        int fd = accept(server, nullptr, nullptr);
        if (fd >= 0) std::thread(serve, fd, delay).detach();
    }
}
