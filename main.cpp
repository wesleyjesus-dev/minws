#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

void handle_connection(int client_fd) {
    if (client_fd == -1) {
        std::cout << "Error accepting connection" << std::endl;
        return;
    }

    char buffer[1024];
    ssize_t result = read(client_fd, buffer, sizeof(buffer));

    std::cout.write(buffer, result);

    std::string response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>";
    write(client_fd, response.c_str(), response.size());
    close(client_fd);
}

int main() {
    const int socket_file_descriptor = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_file_descriptor == -1) {
        std::cout << "Error creating socket" << std::endl;
        return 1;
    }

    struct sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    int bind_result = bind(socket_file_descriptor, (sockaddr*)&addr, sizeof(addr));
    if (bind_result == -1) {
        std::cout << "Error binding socket" << std::endl;
        return 1;
    }

    int listen_result = listen(socket_file_descriptor, 5);
    if (listen_result == -1) {
        std::cout << "Error listening on socket" << std::endl;
        return 1;
    }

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
            handle_connection(client_fd);
            _exit(0);
        }
        close(client_fd);
    }




    return 0;
}
