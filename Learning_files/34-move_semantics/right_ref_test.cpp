#include <iostream>
#include <utility>

// 两个重载：靠实参是左值还是右值来选择
void check(int&) { std::cout << "int&  绑定（左值）" << std::endl; }
void check(int&&) { std::cout << "int&& 绑定（右值）" << std::endl; }

int main() {
    int&& a = 10;  // 右值引用绑定临时值，生命周期延长到 a 的作用域结束
    a = 20;        // a 有名字，本身是左值，可以修改

    int b = 1;
    // int&& bad = b;   // 错误：右值引用不能绑左值
    // int&  bad2 = 10; // 错误：普通左值引用不能绑右值

    check(b);             // b 是左值 → 选 int&
    check(30);            // 30 是右值 → 选 int&&
    check(std::move(b));  // std::move 把左值转成右值 → 选 int&&

    std::cout << "a = " << a << ", b = " << b << std::endl;
    int x = 0;
    std::cout << &++x << std::endl;
    int d = 0;
    int&& c = std::move(d);
}
