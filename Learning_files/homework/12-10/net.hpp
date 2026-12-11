// net.h
#pragma once
#include <string>
#include <iostream>

// 1. 罯点类：Endpoint
// 用来表示一个端点，比如 IP 地址和端口号
class Endpoint {
public:
    Endpoint(int fd, std::string peer) : fd_(fd), peer_(peer) {
        std::cout << "Construct Endpoint(fd=" << fd << ", peer=" << peer << ")" << std::endl;
    }
    virtual ~Endpoint() {
        std::cout << "Destruct Endpoint(fd=" << fd_ << ", peer=" << peer_ << ")" << std::endl;
    }

    int fd() const { return fd_; }
    const std::string& peer() const { return peer_; }

protected:
    int fd_ = -1;
    std::string peer_;
};
 