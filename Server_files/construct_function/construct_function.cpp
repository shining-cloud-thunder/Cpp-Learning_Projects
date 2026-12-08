#include <iostream>

extern "C"{
    #include <string.h>
    #include <stdint.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
}

class TcpSocket{
    public:
    int m_socket_fd;

    private:
    std::string m_ip;
    uint16_t m_port;

    public:
    /// @brief constructor
    TcpSocket(std::string ip, uint16_t port):m_ip(ip), m_port(port){
        int ret = socket(AF_INET, SOCK_STREAM, 0);
        if(ret < 0){
            std::cerr << "socket failed" << std::endl;
            return;
        }
        m_socket_fd = ret;

        struct sockaddr_in addr;
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = inet_addr(ip.c_str());
        addr.sin_port = htons(port);
        if(bind(m_socket_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0){
            std::cerr << "bind failed" << std::endl;
            return;
        }
        std::cout << "bind success" << std::endl;

        if(listen(m_socket_fd, 1024) < 0){
            std::cerr << "listen failed" << std::endl;
            return;
        }
        std::cout << "listen success" << std::endl;

    }
};


int main(){
    TcpSocket test_socket("0.0.0.0", 9001);
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_fd = accept(test_socket.m_socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if(client_fd < 0){
        std::cerr << "accept failed" << std::endl;
        return -1;
    }

    while(true){
        char msg[1024];
        ssize_t ret = recv(client_fd, msg, 1023, 0);
        msg[ret] = '\0';
        if(ret == 0){
            break;
        }
        if(ret < 0){
            std::cerr << "recv failed" << std::endl;
            return -1;
        }
        std::cout << "client msg: " << msg << std::endl;
    }
    return 0;
}