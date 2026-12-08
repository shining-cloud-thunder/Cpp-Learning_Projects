#include "TcpConnection.hpp"
#include "../12.3/comprehensive_exer.hpp"
using namespace std;
int main(){
    TcpAddress client_addr;
    TcpListener listener;
    listener.init();
    listener.start();
    int client_fd = listener.accept_client(client_addr);
    listener.accept_client(client_addr);

    TcpConnection* conn = new TcpConnection(client_fd);
    std::cout << conn->getPeerAddr().get_ip() << std::endl;
    delete conn;
}
