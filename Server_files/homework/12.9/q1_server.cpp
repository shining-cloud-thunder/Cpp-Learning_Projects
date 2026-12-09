// 题目一：服务器基类和两个派生类（单继承和多态）
#include "../net_class_integration/net_class_integration.hpp"

int main() {
    HttpServer http("HTTP-1", 8080, "/var/www");
    EchoServer echo("ECHO-1", 9000, 8);

    // 基类指针数组：只能按值传首地址，n 按值传
    Server *arr[2] = {&http, &echo};
    run_all(arr, 2);

    // 对象切片：copy 只有 Server 这一部分，没有 HttpServer 的 m_doc_root
    Server copy = http;
    std::cout << copy.handle("/index.html") << std::endl;
    // 为什么不一样：copy 是 Server 对象，不是指针/引用，虚函数不会动态绑定，
    // 所以调的是 Server::handle；而 http.handle 走的是 HttpServer::handle。

    return 0;
}
