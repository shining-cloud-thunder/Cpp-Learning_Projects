// session.h
#pragma once
#include <string>

class Session {
public:
    virtual ~Session() = 0;                    // 第三题会来验证这一行为什么必须写
    virtual void onReadable() = 0;
    virtual std::string onWritable() = 0;     // 返回要写回客户端的数据
    virtual bool closed() const = 0;
    virtual const char* typeName() const = 0;
    int fd() const { return fd_; }
protected:
    Session(int fd) : fd_(fd) {}
    int fd_ = -1;
};
