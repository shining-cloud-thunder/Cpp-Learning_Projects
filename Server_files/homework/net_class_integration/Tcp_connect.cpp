#include "net_class_integration.hpp"

// [FIX] 删掉了这里原来的两个全局变量 m_log_file / instance：
// 它们是全局变量，不是 Logger 类的静态成员，定义不了 Logger::m_log_file，
// 所以既没解决链接错误，还让下面的 instance 一直是空指针。

int main(){
    TcpListener my_listener;
    // bind + listen
    my_listener.start();
    // accept one client
    int conn_fd = my_listener.acceptOneClient();
    if(conn_fd == -1){
        perror("accept");
        return -1;
    }
    // 接收客户端地址
    TcpAddress peer_addr = my_listener.getClientAddr();
    // 创建TcpConnection实例
    TcpConnection conn(conn_fd, peer_addr);
    // 接收消息
    while(conn.is_valid()){
        char buf[1024];
        ssize_t ret = conn.recv_msg(buf, sizeof(buf));
        if(ret > 0){
            // 打印接收到的消息
            std::cout << "recv_msg: " << buf << std::endl;
            // Logger存储
            // [FIX] 原来直接用一个空的全局指针 instance，必崩；改成走单例接口
            Logger::getInstance()->log(Logger::INFO, buf);
        }
    }
}