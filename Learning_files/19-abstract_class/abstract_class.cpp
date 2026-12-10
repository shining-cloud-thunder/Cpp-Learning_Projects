#include <iostream>
#include <string>   // 用 std::string 就显式包含，不靠 iostream 间接带入

extern "C"{
    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <unistd.h>
}
/*
抽象类：不能实例化，只能作为基类被继承

纯虚函数与抽象类
实现:
class IHandler，父类，抽象类，
二个纯虚接口
virtual void handle(int fd, const std::string& msg) = 0;
virtual std::string name() const = 0;

派生
EchoHandler、
(输出 ECHO:内容)
(输出 OK用户名)
验收: main 里 IHandler* hs[2] = {&echo, &login};
循环调 name()和 handle()，输出 ECHO:内容和 OK用户名
*/

// 接口类：只有纯虚函数、没有数据成员，名字习惯带 I 前缀
// 只要类里有 "= 0" 的纯虚函数，它就是抽象类，不能创建对象
class IHandler {

    public:
    // 抽象类被基类指针 delete 时必须虚析构，是接口类的标准搭配
    virtual ~IHandler() {}

    // 纯虚函数：只声明不实现，强制派生类给出自己的版本
    virtual void handle(int fd, const std::string& msg) const = 0;
    virtual std::string name() const = 0;
};

class LoginHandler : public IHandler {
    std::string username;   // 用户名是这个 handler 自己的数据，所以放在这里而不是基类

    public:
    LoginHandler(const std::string& username) : username(username) {}

    // override 让编译器检查签名是否和基类纯虚函数完全一致，写错了会直接报错
    // fd 表示"往哪里写"：传 1(STDOUT_FILENO) 就是终端，真实服务端传的是 socket
    // 第二个参数不写名字，表示这个版本用不到它（避免 unused parameter 警告）
    void handle(int fd, const std::string&) const override {
        dprintf(fd, "OK %s\n", username.c_str());
    }
    std::string name() const override {
        return "LoginHandler";
    }
};

class EchoHandler : public IHandler {

    public:
    // 没有自己的数据成员，用默认构造即可
    EchoHandler() = default;

    // 注意：局部变量千万别再叫 fd，否则会和形参 fd 重名导致编译错误
    void handle(int fd, const std::string& msg) const override {
        // dprintf = printf 的"写进 fd 版"：同样按格式串拼字符串，但输出目标是文件描述符 fd
        // 传 1 就是终端；传 socket 的 fd 就是发给客户端。fprintf 要的是 FILE*，dprintf 要的是裸 fd
        dprintf(fd, "ECHO: %s\n", msg.c_str());
    }
    std::string name() const override {
        return "EchoHandler";
    }
};

int main(){
    EchoHandler echo;
    LoginHandler login("alice");

    // 关键一步：用基类指针数组装不同的派生类对象，类型被统一成 IHandler*
    // 能这么写是因为派生类对象"是一个" IHandler（is-a 关系）
    IHandler* hs[2] = {&echo, &login};

    // 循环里只有一行 handle() 调用，却能产生两种不同输出 —— 这就是多态
    // 静态类型是 IHandler*，真正执行哪个版本由对象的动态类型决定（动态绑定）
    for (int i = 0; i < 2; ++i) {
        std::cout << "[" << hs[i]->name() << "]" << std::endl;
        hs[i]->handle(STDOUT_FILENO, "hello");   // STDOUT_FILENO 就是 1，写到终端
    }
    return 0;
}