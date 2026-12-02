#ifndef NETWORK_SERVER_HPP
#define NETWORK_SERVER_HPP
#include <string>
#include <iostream>

extern "C"
{
    #include <sys/socket.h>
}

namespace network_server
{
    std::string ip;
    int port;
    int socket_fd;
    int client_fd;
    void init() {
        int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (socket_fd < 0) {
            std::cout << "socket failed" << std::endl;
            return;
        }
        // bind socket to ip and port
        // listen socket
        // accept client
        // close socket

        std::cout << "network_server init" << std::endl;
    };
    namespace logger
    {
        std::string log_file_path;
        std::string msg;
        int log_msg(const char* file_path, char* msg){
            // open log file
            // write log msg
            // close log file
            return 0;
        };
    }
}

#endif
