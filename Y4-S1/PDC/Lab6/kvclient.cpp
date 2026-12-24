#include <iostream>

#include "net.h"

int main() {
    int fd = connectServer();
    if (fd < 0) {
        std::cerr << "cannot connect\n";
        return 1;
    }
    std::string cmd, reply;
    while (std::getline(std::cin, cmd)) {
        if (!request(fd, cmd, reply)) return 1;
        std::cout << cmd << " -> " << reply << "\n";
    }
    close(fd);
}
