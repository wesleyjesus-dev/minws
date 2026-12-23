//
// Created by Wesley Jesus on 22/12/26.
//
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <csignal>

#include "http.h"
#include "server.h"

int Server::start(int port) {

    // informed to ignore child processes
    signal(SIGCHLD, SIG_IGN);

    int socket_file_descriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_file_descriptor == -1) {
        std::cout << "Error creating socket" << std::endl;
        return -1;
    }

    sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    int d = 1;
    // informed to reuse address
    int setsocket_result = setsockopt(socket_file_descriptor, SOL_SOCKET, SO_REUSEADDR, &d, sizeof(d));
    if (setsocket_result == -1) {
        std::cout << "Error setting socket options" << std::endl;
        return -1;
    }

    int bind_result = bind(socket_file_descriptor, (sockaddr*)&addr, sizeof(addr));
    if (bind_result == -1) {
        std::cout << "Error binding socket" << std::endl;
        return 1;
    }

    int listen_result = listen(socket_file_descriptor, SOMAXCONN);
    if (listen_result == -1) {
        std::cout << "Error listening on socket" << std::endl;
        return 1;
    }

    Http http;
    while (true) {
        socklen_t socklen = sizeof(sockaddr_in);
        sockaddr_in client_addr = {};
        int client_fd = accept(socket_file_descriptor, (sockaddr*)&client_addr, &socklen);
        if (client_fd == -1) {
            std::cout << "Error accepting connection" << std::endl;
            continue;
        }
        int pid = fork();
        if (pid == 0) {
            close(socket_file_descriptor);
            http.handler_request(client_fd);
            _exit(0);
        }
        close(client_fd);
    }

    return 0;
}
