#include <cstdio>

#include "q2_virtual_inherit.hpp"

int main() {
    std::printf("sizeof(Endpoint)     = %zu\n", sizeof(Endpoint));
    std::printf("sizeof(Readable)     = %zu\n", sizeof(Readable));
    std::printf("sizeof(Writable)     = %zu\n", sizeof(Writable));
    std::printf("sizeof(DuplexSocket) = %zu\n", sizeof(DuplexSocket));

    DuplexSocket d(3, "1.2.3.4:80");
    std::printf("d.fd() = %d, d.peer() = %s\n", d.fd(), d.peer().c_str());

    // TODO(第 1 步)：在这里写下四个大小分别多出来哪些字节、各是什么
    /*
    sizeof(Endpoint)     = 48
    sizeof(Readable)     = 56
    sizeof(Writable)     = 56
    sizeof(DuplexSocket) = 64
    */

    // TODO(第 2 步)：在这里写下观察到的构造 / 销毁顺序，以及为什么
    /*
    Construct Endpoint(fd=3, peer=1.2.3.4:80)
    Construct Readable(fd=3, peer=1.2.3.4:80)
    Construct Writable(fd=3, peer=1.2.3.4:80)
    Construct DuplexSocket(fd=3, peer=1.2.3.4:80)
    d.fd() = 3, d.peer() = 1.2.3.4:80
    Destruct DuplexSocket(fd=3, peer=1.2.3.4:80)
    Destruct Writable(fd=3, peer=1.2.3.4:80)
    Destruct Readable(fd=3, peer=1.2.3.4:80)
    Destruct Endpoint(fd=3, peer=1.2.3.4:80)    
    */
    // TODO(第 3 步)：d.fd() 是 3 说明 Readable / Writable 里的 Endpoint(fd, peer) 被忽略了，
    //                为什么？最派生类初始化虚基类的规则是什么？
    /*
    1. 子类的构造函数会先调用基类的构造函数
    2. 子类的析构函数会先调用基类的析构函数
    */
    // TODO(第 4 步)：场景判断，菱形虚拟继承 vs 各自持有引用，你选哪个，理由是什么
    
    /*
    1. 菱形虚拟继承：每个子类只有一份基类的实例，避免了重复存储
    2. 各自持有引用：每个子类都有自己的基类实例，每个实例都有自己的引用，导致了重复存储
    3. 选择菱形虚拟继承，避免了重复存储，提高了效率
    */
    return 0;
}
