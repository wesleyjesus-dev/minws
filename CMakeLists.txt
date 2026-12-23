cmake_minimum_required(VERSION 4.4)
project(minws)

set(CMAKE_CXX_STANDARD 20)

add_executable(minws main.cpp
        server.h
        server.cpp
        http.h
        http.cpp
)
