#include "Message_class.hpp"

int main() {

    // 定义
    Message a("hello", 5);
    Message b = a;

    std::printf("%s\n", a.data()); // hello
    std::printf("%s\n", b.data()); // hello
    std::printf("%p\n", a.data()); // 0x5d39b89402b0
    std::printf("%p\n", b.data()); // 0x5d39b89402d0

    // 深拷贝，a和b的data_指向不同的内存地址，运算符重载
    b = a;
    std::printf("%s\n", a.data()); // hello
    std::printf("%s\n", b.data()); // hello
    std::printf("%p\n", a.data()); // 0x5d39b89402b0
    std::printf("%p\n", b.data()); // 0x5d39b89402d0
    

    // 浅拷贝，指向相同的内存地址
    Message1 c;

    std::printf("%s\n", c.data()); // hello
    std::printf("%p\n", c.data()); // 0x6235d11e6030

    // 系统拷贝构造函数，指向相同的内存地址
    Message1 d = c;
    std::printf("%s\n", d.data()); // hello
    std::printf("%p\n", d.data()); // 0x6235d11e6030

    return 0;
}