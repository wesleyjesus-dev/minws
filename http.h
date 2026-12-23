//
// Created by Wesley Jesus on 22/12/26.
//

#ifndef MINWS_HTTP_H
#define MINWS_HTTP_H
#include <string>


class Http {
public:
    std::string get_route(char buffer[], ssize_t result);
    void handler_request(int client_fd);
};


#endif //MINWS_HTTP_H