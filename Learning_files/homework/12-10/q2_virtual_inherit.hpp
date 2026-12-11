// 第二题 虚拟继承：Readable / Writable 共享同一个 Endpoint 子对象
//
// 要做的事情：
// 1. 打印四个大小：sizeof(Endpoint)、sizeof(Readable)、sizeof(Writable)、sizeof(DuplexSocket)。
//    逐个解释多出来的字节是什么（一个对象里有几个虚函数表指针、虚基类的信息放在哪），
//    写上你的编译器和系统。
// 2. 每个构造函数里加一句 printf，把构造顺序、销毁顺序都打出来，说明为什么是这个顺序。
// 3. 只在 DuplexSocket 的构造函数里初始化虚基类，构造 DuplexSocket d(3, "1.2.3.4:80");
//    确认 d.fd() 是 3。（Readable / Writable 构造函数里写的 Endpoint(fd, peer) 会被忽略）
// 4. 场景判断：Readable 换成 HasHeartbeat（定时发心跳），Writable 换成 HasRateLimit（发送限速），
//    两者要看同一个 fd、同一份发送缓冲。用菱形虚拟继承建模，和让两者各自持有一个 Session& 引用，
//    你选哪个？说明理由，没有标准答案。
#pragma once

#include <string>
#include <iostream>
#include <unistd.h>
#include "net.hpp"

class Readable : virtual public Endpoint {
public:
    Readable(int fd, const std::string& peer) : Endpoint(fd, peer) {
        // TODO(第 2 步)：printf 构造日志
        std::cout << "Construct Readable(fd=" << fd << ", peer=" << peer << ")" << std::endl;
    }

    virtual ~Readable() {
        std::cout << "Destruct Readable(fd=" << fd_ << ", peer=" << peer_ << ")" << std::endl;
    }

    // TODO：需要的话在这里加自己的接口（比如 virtual ssize_t readFrom(...)）
    virtual ssize_t readFrom(char* buf, size_t len) {
        std::cout << "ReadableFrom(fd=" << fd_ << ", peer=" << peer_ << ", buf=" << buf << ", len=" << len << ")" << std::endl;
        return ::read(fd_, buf, len);
    }
};

class Writable : virtual public Endpoint {
public:
    Writable(int fd, const std::string& peer) : Endpoint(fd, peer) {
        // TODO(第 2 步)：printf 构造日志
        std::cout << "Construct Writable(fd=" << fd << ", peer=" << peer << ")" << std::endl;
    }

    virtual ~Writable() {
        std::cout << "Destruct Writable(fd=" << fd_ << ", peer=" << peer_ << ")" << std::endl;
    }

    // TODO：需要的话在这里加自己的接口（比如 virtual ssize_t writeTo(...)）
    virtual ssize_t writeTo(const char* buf, size_t len) {
        std::cout << "WritableTo(fd=" << fd_ << ", peer=" << peer_ << ", buf=" << buf << ", len=" << len << ")" << std::endl;
        return ::write(fd_, buf, len);
    }
};

class DuplexSocket : public Readable, public Writable {
public:
    // 虚基类 Endpoint 只由最派生类 DuplexSocket 初始化
    DuplexSocket(int fd, const std::string& peer)
        : Endpoint(fd, peer), Readable(fd, peer), Writable(fd, peer) {
        // TODO(第 2 步)：printf 构造日志
        std::cout << "Construct DuplexSocket(fd=" << fd << ", peer=" << peer << ")" << std::endl;
    }

    // TODO(第 2 步)：printf 析构日志，观察销毁顺序
    ~DuplexSocket() {
        std::cout << "Destruct DuplexSocket(fd=" << fd_ << ", peer=" << peer_ << ")" << std::endl;
    }
};
