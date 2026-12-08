#ifndef TCP_CONNECTION_HPP
#define TCP_CONNECTION_HPP
#include "../12.3/comprehensive_exer.hpp"
#include <netinet/in.h>
#include <sys/socket.h>

class TcpConnection
{
public:
    TcpConnection(int sockfd);
    ~TcpConnection(){
        if(m_is_valid){
            close(m_fd);
            std::cout << "~TcpConnection 自动关闭连接 fd= " << m_fd << std::endl;
            m_conn_count--;
        }
        m_is_valid = false;
    };
    
    // 默认构造函数
    TcpConnection(){
        m_fd = -1;
        m_peer_addr = TcpAddress();
        m_is_valid = false;
    };

    TcpConnection(int fd, const TcpAddress &addr){
        m_conn_count++;
        m_fd = fd;
        m_peer_addr = addr;
        m_is_valid = true;
    };
    TcpConnection(const TcpConnection &conn){
        m_fd = conn.m_fd;
        m_peer_addr = conn.m_peer_addr;
        m_is_valid = conn.m_is_valid;
    };

    static size_t get_online_count(){
        return m_conn_count;
    };

    bool is_valid() { return m_is_valid; };

    void reset(){
        m_fd = -1;
        m_peer_addr = TcpAddress();
        m_is_valid = false;
    };

    TcpAddress getPeerAddr(){
        return m_peer_addr;
    }

private:
    static int m_conn_count;
    int m_fd;
    TcpAddress m_peer_addr;
    bool m_is_valid;
};

#endif // !TCP_CONNECTION_HPP