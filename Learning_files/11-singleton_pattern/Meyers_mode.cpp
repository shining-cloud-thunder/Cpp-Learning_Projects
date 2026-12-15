#include <iostream>
#include <string>

class One_instance {
private:
    // static 成员属于类而不属于对象，所有实例共享同一份
    inline static const std::string m_msg = "One_instance";

    // 构造、析构都私有：外部既不能 new，也不能 delete，
    // 只能通过 getInstance() 拿到唯一实例的引用
    One_instance() = default;
    ~One_instance() = default;

    // 禁止拷贝和赋值，否则能悄悄造出第二个“实例”，单例就名存实亡
    One_instance(const One_instance &) = delete;
    One_instance &operator=(const One_instance &) = delete;

public:
    // Meyers 单例核心：函数内的局部 static
    // 1. 懒汉：第一次调用到这里才构造，不调用就不创建
    // 2. 线程安全：C++11 起局部 static 的初始化由编译器加锁保证，多线程首次调用也只构造一次
    // 3. 自动析构：拥有静态存储期，main 结束后由运行时析构，不需要手写 delete
    static One_instance &getInstance() {
        static One_instance instance;
        return instance;
    }

    // const 成员函数：不修改对象；返回 const 引用，避免拷贝一份 string
    const std::string &getMsg() const { return m_msg; }
};

int main() {
    // 拿到的是唯一实例的引用，不会创建副本
    One_instance &one_instance = One_instance::getInstance();
    One_instance &same = One_instance::getInstance();   // 再取一次

    std::cout << one_instance.getMsg() << std::endl;
    // 两次调用拿到同一个对象，地址相同才说明单例生效
    std::cout << (&one_instance == &same ? "同一对象" : "不同对象") << std::endl;
    return 0;
}
