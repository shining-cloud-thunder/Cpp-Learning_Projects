// 第一题 抽象类：Session 接口 + 定长槽位表
//
// 要求：
// 1. 两个派生类：EchoSession（原样回显）、UpperSession（转大写）。收到的数据存 std::string in_;
// 2. 主循环里只准通过 Session* 调虚函数：不许在循环里判断「这个连接是回显还是转大写」，
//    加新协议时循环一行都不改。
// 3. 四个槽位都占满时，新连接直接 close 并打日志，服务端不能崩。
// 4. 日志带上类型名和对端地址：[EchoSession 127.0.0.1:53211] read 5 bytes
#pragma once

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstdint>
#include <cstdio>
#include <string>

#include "session.hpp"

// 已给：内部完成 socket / bind / listen，失败返回 -1
inline int createListenSocket(int port) {
    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        std::perror("socket");
        return -1;
    }

    // 地址复用：服务重启时 TIME_WAIT 状态的端口也能立刻 bind
    int opt = 1;
    ::setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(static_cast<uint16_t>(port));

    if (::bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::perror("bind");
        ::close(fd);
        return -1;
    }

    if (::listen(fd, SOMAXCONN) < 0) {
        std::perror("listen");
        ::close(fd);
        return -1;
    }

    return fd;
}

// 派生类一：原样回显
class EchoSession : public Session {
public:
    EchoSession(int fd, const std::string& peer) : Session(fd), peer_(peer) {}
    EchoSession(int fd) : Session(fd) {}
    ~EchoSession() {}
    void onReadable() override {
        // TODO(要求 1、4)：
        // 1. 用 ::read(fd_, buf, sizeof(buf)) 读数据，追加到 in_
        // 2. 返回 0（对端关闭）或 -1（出错）时置 closed_ = true
        // 3. 打日志：[EchoSession 对端地址] read N bytes
        char buf[1024];
        int n = ::read(fd_, buf, sizeof(buf));
        if (n <= 0) {
            closed_ = true;
            return;
        }
        in_.append(buf, n);
        printf("[%s %s] read %d bytes\n", typeName(), peer_.c_str(), n);
        out_ = in_; // 回显：收到的数据直接写回
    }

    std::string onWritable() override {
        // TODO(要求 1)：回显 —— 把 in_ 的内容作为返回值交出去，然后清空 in_
        std::string out_ = in_;
        in_.clear();
        return out_;
    }

    bool closed() const override { return closed_; }
    const char* typeName() const override { return "EchoSession"; }

private:
    std::string peer_;      // 对端地址，日志用：[EchoSession 127.0.0.1:53211]
    std::string in_;        // 收到的数据
    std::string out_;       // 待写回的数据
    bool closed_ = false;
};

// 派生类二：把收到的数据转成大写再回写
class UpperSession : public Session {
public:
    UpperSession(int fd, const std::string& peer) : Session(fd), peer_(peer) {}

    void onReadable() override {
        // TODO(要求 1、4)：和 EchoSession 一样的读逻辑，日志里的类型名换成 UpperSession
        char buf[1024];
        int n = ::read(fd_, buf, sizeof(buf));
        if (n <= 0) {
            closed_ = true;
            return;
        }
        in_.append(buf, n);
        printf("[%s %s] read %d bytes\n", typeName(), peer_.c_str(), n);
        out_ = in_; // 转大写：收到的数据直接写回
    }

    std::string onWritable() override {
        // TODO(要求 1)：把 in_ 逐字符转成大写，作为返回值交出去，然后清空 in_
        // 转成大写
        for (char& c : in_) {
            c = ::toupper(c);
        }
        std::string out_ = in_;
        in_.clear();
        return out_;
    }

    bool closed() const override { return closed_; }
    const char* typeName() const override { return "UpperSession"; }

private:
    std::string peer_;      // 对端地址，日志用：[UpperSession 127.0.0.1:53211]
    std::string in_;        // 收到的数据
    std::string out_;       // 待写回的数据
    bool closed_ = false;
};
