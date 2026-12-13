cmake_minimum_required(VERSION 3.15)
project(lab7_sockets LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    add_executable(tcp_client tcp_client/tcp_client.cpp)
    target_link_libraries(tcp_client PRIVATE ws2_32)

    add_executable(tcp_server tcp_server/tcp_server.cpp)
    target_link_libraries(tcp_server PRIVATE ws2_32)

    add_executable(udp_client udp_client/udp_client.cpp)
    target_link_libraries(udp_client PRIVATE ws2_32)

    add_executable(udp_server udp_server/udp_server.cpp)
    target_link_libraries(udp_server PRIVATE ws2_32)
endif()