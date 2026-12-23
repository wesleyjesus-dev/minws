//
// Created by Wesley Jesus on 22/12/26.
//

#include "http.h"

#include <iostream>
#include <unistd.h>

std::string Http::get_route(char buffer[], ssize_t result) {
    std::string_view request_line(buffer, result);
    std::string_view::size_type first_space_index = request_line.find(' ');
    first_space_index += 1;
    std::string_view::size_type second_space_index = request_line.find(' ', first_space_index);
    return std::string(request_line.substr(first_space_index , second_space_index - first_space_index));
}

void Http::handler_request(int client_fd) {
    if (client_fd == -1) {
        std::cout << "Error accepting connection" << std::endl;
        return;
    }

    char buffer[1024];
    ssize_t result = read(client_fd, buffer, sizeof(buffer));

    std::string route = get_route(buffer, result);
    std::cout << "Route: " << route << std::endl;
    std::cout.write(buffer, result);
    std::cout.flush();

    std::string response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>";
    write(client_fd, response.c_str(), response.size());
    close(client_fd);
}
