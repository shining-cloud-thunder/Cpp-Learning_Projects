#ifndef SOCKET_CLASS_TEST
#define SOCKET_CLASS_TEST

#include <iostream>
#include <string>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

extern "C" {
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
}

class SocketClassTest
{
public:
    std::string ip;
    int port;
    int socket_fd;
    int client_fd;
    struct sockaddr_in client_addr;


    int create_socket(){
        this->socket_fd = socket(AF_INET, SOCK_STREAM, 0);
        if(this->socket_fd < 0){
            std::cerr << "Error: socket()" << std::endl;
            return -1;
        }
        std::cout << "Socket created successfully" << std::endl;
        return 0;
    }
    
    int bind_socket(){
        std::string ip = this->ip;
        int port = this->port;
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr(ip.c_str());
        server_addr.sin_port = htons(port);
        if(bind(this->socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0){
            std::cerr << "Error: bind()" << std::endl;
            return -1;
        }
        return 0;
    }

    int listen_socket(int backlog){
        if(listen(socket_fd, backlog) < 0){
            std::cerr << "Error: listen()" << std::endl;
            return -1;
        }
        return 0;
    }

    int accept_socket(){
        int client_addr_len = sizeof(client_addr);
        int client_fd = accept(socket_fd, (struct sockaddr *)&client_addr, (unsigned int *)&client_addr_len);
        if(client_fd < 0){
            std::cerr << "Error: accept()" << std::endl;
            return -1;
        }
        return 0;
    }
};

#endif