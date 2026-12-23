#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <csignal>
#include "server.h"

int main() {
    Server server;
    int result = server.start(8080);
    if (result != 0) {
        std::cerr << "Failed to start server" << std::endl;
        return -1;
    }
    return 0;
}
