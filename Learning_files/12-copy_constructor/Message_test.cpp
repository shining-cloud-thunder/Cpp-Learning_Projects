#include "Message_class.hpp"

int main(){

    // 拷贝构造
    Message a("hello", 5);
    Message b = a;

    // std::cout << b.data() << std::endl;
    // std::cout << b.size() << std::endl;
    // printf("%p\n", b.data());
    // printf("%p\n", a.data());
    return 0;
}