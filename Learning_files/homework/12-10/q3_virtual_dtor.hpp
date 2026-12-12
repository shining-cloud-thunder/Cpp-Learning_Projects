// 第三题 虚析构
//
// 要做的事情：
// 1. 先按现在的样子跑一遍，看打印了几行。
//    回答：~Derived 为什么没执行？buf 里那 1KB 数据本来该由谁释放？它释放了吗？
// 2. 给 Base 的析构加上 virtual，再跑，两行都出来了。
// 3. 回到第一题：把 Session 的析构改成纯虚 virtual ~Session() = 0;，
//    在 session.cpp 里写 Session::~Session() {}。
//    回答：纯虚析构为什么还必须写函数体？把函数体删掉重编，把链接错误原文贴上来。
// 4. 反例：从你的服务器里挑一个类（比如 Buffer 或 EpollPoller），
//    说明它为什么不该让析构是虚的（提示：它会被继承、会通过基类指针删除吗？）。
// 5. 陷阱题：第一题的 clients[i] 是 Session*，delete clients[i] 时执行的是谁的析构？
//    如果把 Session::~Session() 写成非虚，你会看到什么现象、从哪看出问题？
#pragma once

#include <iostream>
#include <string>

struct Base {
    virtual ~Base() { std::cout << "~Base\n"; }        // 先不加 virtual
};

struct Derived : Base {
    std::string buf;                           // 1KB 数据，不用 new[]
    Derived() : buf(1024, 'x') {}
    ~Derived() { std::cout << "~Derived\n"; }
};
