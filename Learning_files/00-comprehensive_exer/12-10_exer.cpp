/*
练习:
在网络服务器中，有一个基类Server(有缓冲区成员变量)，
以及由多个派生类(比如TCPServer(有字节流缓冲区成员变量)、
UDPServer(有数据报缓冲区成员变量)
分别在构造函数中申请资源和在析构函数中释放资源，使用虚析构函数实现基类以及派生类的资源申请和释放的闭环操作
*/
#include <cstddef>
#include <cstring>
#include <iostream>

// 基类: 持有一块公共缓冲区，构造时申请，析构时释放
class Server {
private:
    char *buffer_;     // 公共缓冲区: 由基类负责申请和释放
    std::size_t size_; // 缓冲区字节数
public:
    // 派生类和 main 通过这两个接口使用缓冲区，buffer_ 本身保持私有
    std::size_t size() const { return size_; }
    char *data() { return buffer_; }

    Server(std::size_t size = 1024) : buffer_(new char[size]), size_(size) {
        std::cout << "Server 构造: 申请 " << size_ << " 字节缓冲区" << std::endl;
    }

    // 关键: 析构必须是 virtual。这样 delete 基类指针时，
    // 会先执行派生类析构，再执行这里的基类析构，两段资源都能释放
    virtual ~Server() {
        delete[] buffer_;
        std::cout << "~Server 析构: 释放基类缓冲区" << std::endl;
    }
};

// 派生类1: TCP 服务器，额外持有一块字节流缓冲区
class TCPServer : public Server {
private:
    std::size_t kStreamSize = 512; // 字节流缓冲区大小
    char *stream_;                 // 派生类自己的资源
public:
    // 构造顺序: 先 Server(1024)，再申请自己的 stream_
    TCPServer() : Server(1024), stream_(new char[kStreamSize]) {
        std::cout << "TCPServer 构造: 申请字节流缓冲区 " << kStreamSize << " 字节" << std::endl;
    }

    // 析构顺序: 先释放 stream_，函数结束后自动调用 ~Server 释放基类缓冲区
    ~TCPServer() {
        delete[] stream_;
        std::cout << "~TCPServer 析构: 释放字节流缓冲区" << std::endl;
    }
};

// 派生类2: UDP 服务器，额外持有一块数据报缓冲区
class UDPServer : public Server {
private:
    std::size_t kDatagramSize = 128;                  // 数据报缓冲区大小
    char *datagram_;                                  // 派生类自己的资源
public:
    UDPServer() : Server(512), datagram_(new char[kDatagramSize]) {
        std::cout << "UDPServer 构造: 申请数据报缓冲区 " << kDatagramSize << " 字节" << std::endl;
    }

    ~UDPServer() {
        delete[] datagram_;
        std::cout << "~UDPServer 析构: 释放数据报缓冲区" << std::endl;
    }
};

int main() {
    // 用基类指针统一管理不同的派生类对象
    Server *servers[] = {new TCPServer(), new UDPServer()};

    for (Server *server : servers) {
        // 演示缓冲区确实可用：往里面写几个字节
        std::memset(server->data(), 'h', 1);
        std::cout << "使用对象: 基类缓冲区 " << server->size()
                  << " 字节, 首字节 = " << server->data()[0] << std::endl;

        // 关键验证点: 这里只有一个 delete，但两套资源都会被释放
        delete server;
    }

    return 0;
}
