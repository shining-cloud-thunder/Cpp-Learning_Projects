#include "comprehensive_exer.hpp"
#include <iostream>
#include <string>
#include <cstdint>
#include <iostream>

int main(){
    using namespace std;
    TcpListener my_listener;
    my_listener.init();
    my_listener.start();
    TcpAddress client_addr;
    int client_fd = my_listener.accept_client(client_addr);
    if (client_fd == -1)
    {
        perror("accept");
        return -1;
    }
    char msg[1024];
    ssize_t ret = my_listener.recv_form_client(client_fd, msg, 1024);
    if(ret == -1){
        perror("recv");
        return -1;
    }
    cout << "client msg: " << msg << endl;
}