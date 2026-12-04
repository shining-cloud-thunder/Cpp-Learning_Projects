#include "socket_class_test.hpp"

int main(){
    SocketClassTest test_socket;
    test_socket.ip = "0.0.0.0";
    test_socket.port = 9001;
    test_socket.create_socket();
    test_socket.bind_socket();
    test_socket.listen_socket(10);
    test_socket.accept_socket();
}
