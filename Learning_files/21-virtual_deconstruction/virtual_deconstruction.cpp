/*
虚析构函数

要点:
    1. 基类析构函数不是 virtual 时，用 Base* 删除 Derived 对象，只会调 ~Base，
       Derived 的析构根本不会执行 → 资源泄漏 + 未定义行为
    2. 只要基类的析构是 virtual，delete 时会先 ~Derived 再 ~Base
*/
#include <iostream>

class Base {
    int *data; // 私有成员: 本类可访问，派生类和 main 都不行

public:
    Base() : data(new int(100)) {}
    virtual ~Base() {
        delete data;
        std::cout << "~Base 执行了" << std::endl;
    } // 关键: 虚析构

    // main 想读 data，只能通过这个 public 函数
    // 它是 Base 自己的成员函数，有权限碰 data；对外只暴露"读"这一个动作
    int *data_ptr() const { return data; }
};

class Derived : public Base {
public:
    Derived() : Base() {}
    ~Derived() { std::cout << "~Derived 执行了" << std::endl; }
};

int main() {
    //   Derived d; // 栈上对象，不是野指针(d 必须指向真实对象才能用 ->)
    //   std::cout << "data = " << *d.data_ptr() << std::endl;

    // 虚析构的验证: 通过基类指针删除派生类对象
    Base *p = new Derived();
    delete p; // 会先 ~Derived 再 ~Base; 把 virtual 去掉，这行输出就永远看不到了

    return 0;
}
