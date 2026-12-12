/*

通过cpp11的auto关键字，可以自动推导变量的类型，避免手动指定类型

*/

#include <iostream>

int main() {
    auto i = 10;
    auto j = 20;
    std::cout << i << std::endl;
    return 0;
}