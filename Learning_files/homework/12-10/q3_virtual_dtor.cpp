#include "q3_virtual_dtor.hpp"

int main() {
    Base* p = new Derived;      // 单个对象
    delete p;                   // 只会打印一行 ~Base

    // ===== 第 4 步：反例（不该让析构是虚的类）=====
    // 选 TcpAddress（Server_files/homework/net_class_integration/net_class_integration.hpp:101）。
    // 理由：
    // 1. 它没有派生类、也不会被继承，只是一个按值传递/返回的地址值类型；
    // 2. 从不通过基类指针 delete，也不放进 unique_ptr<Base>；
    // 3. 所以加 virtual 只有代价没有收益：对象里多一个 8 字节 vptr，
    //    析构变成非平凡（不能 memcpy、不能放共享内存、不能 constexpr），
    //    按值传参和数组布局也都会变大变慢。
    // 判断标准一句话：将来会不会有人写 `Base* p = new Derived; delete p;`？
    // 不会 → 不需要虚析构。
    //
    // ===== 第 5 步：陷阱题 =====
    // Q: clients[i] 是 Session*，delete clients[i] 执行的是谁的析构？
    // A: 执行动态类型的析构。指向 EchoSession 时先执行 ~EchoSession，
    //    再链式调用 ~Session（因为 Session 的析构是虚的）。
    //
    // Q: 如果把 Session::~Session() 写成非虚，会看到什么、从哪看出问题？
    // A: 只执行 ~Session，EchoSession 的 in_/peer_（std::string）不析构，堆内存泄漏；
    //    而且 delete 按 sizeof(Session) 去释放一个 sizeof(EchoSession) 的块，属于未定义行为。
    // 实测（最小复现，Session 非虚析构 + 派生类带 std::string）：
    //   1) 运行时只打印 ~Session，没有 ~EchoSession；
    //   2) g++ 直接给出编译警告：
    //      warning: deleting object of abstract class type 'Session' which has
    //      non-virtual destructor will cause undefined behavior [-Wdelete-non-virtual-dtor]
    //   3) ASan 报 new-delete-type-mismatch：
    //      size of the allocated type:   48 bytes;
    //      size of the deallocated type: 16 bytes.
    // 三个观察点正好对应“从哪看出问题”：析构日志缺失、编译警告、ASan/valgrind。
    // 正常的虚析构输出顺序是：~EchoSession 然后 ~Session。

    return 0;
}
