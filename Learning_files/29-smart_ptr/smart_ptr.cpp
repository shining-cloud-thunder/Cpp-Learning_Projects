/*
智能指针：本质是栈上的对象，析构时自动 delete 它托管的堆内存。

1. unique_ptr  独占所有权，禁止拷贝，只能 std::move 转移所有权   —— 默认首选
2. shared_ptr  共享所有权，内部引用计数归零时才析构              —— 多处共同持有
3. weak_ptr    不拥有、不增加计数，用 lock() 临时提升为 shared_ptr —— 打破循环引用

为什么不用 auto_ptr：C++11 起被废弃，C++17 已从标准库移除，
因为它"拷贝即转移所有权"的语义反直觉，容易在传参时悄悄把指针弄丢。

// 智能指针的作用：
// 1. 自动管理内存
// 2. 避免内存泄漏
// 3. 提供安全的指针操作
*/

#include <memory>
#include <string>
#include <iostream>

class animal {
public:
    static std::string name;
    const int age;

    // 构造/析构打印，用来观察对象到底在什么时候被释放
    animal(int age) : age(age) { std::cout << "  [构造] animal(" << age << ")\n"; }
    ~animal() { std::cout << "  [析构] animal(" << age << ")\n"; }

    animal& setName(std::string n) {
        name = n;
        return *this;
    }
};

std::string animal::name = "animal";

// ---------- 1. unique_ptr：独占所有权 ----------
void demoUnique() {
    std::cout << "--- unique_ptr ---\n";

    // 方式一：make_unique（C++14 起，推荐）
    // 这里的"异常安全"指：构造途中抛异常也不会泄漏内存，不是说它本身不抛异常
    std::unique_ptr<animal> u1 = std::make_unique<animal>(1);
    // 方式二：直接 new
    std::unique_ptr<animal> u2(new animal(2));

    // u1 是独占的，拷贝在编译期就会报错：
    // std::unique_ptr<animal> u3 = u1;        // ❌ 拷贝构造已被 delete

    // 想"给"别人必须 std::move：所有权转移，转移后原指针变成 nullptr
    std::unique_ptr<animal> u3 = std::move(u1);
    std::cout << "  u1 转移后 " << (u1 ? "仍有效" : "已置空") << "\n";  // 已置空

    // 常用接口：用法和裸指针一样
    std::cout << "  u3->age = " << u3->age << "\n";
    animal* raw = u3.get();                    // 只取裸指针，不移交所有权
    std::cout << "  get() 拿到的 age = " << raw->age << "\n";

    u3.reset(new animal(3));                   // 释放旧对象，托管新对象
    // u2、u3 离开作用域自动析构，不需要手写 delete
}

// ---------- 2. shared_ptr：共享所有权 ----------
void demoShared() {
    std::cout << "--- shared_ptr ---\n";

    std::shared_ptr<animal> s1 = std::make_shared<animal>(10);
    std::cout << "  s1 计数 = " << s1.use_count() << "\n";   // 1

    {
        std::shared_ptr<animal> s2 = s1;   // 拷贝只增加计数，不复制对象
        std::cout << "  s2 = s1 后计数 = " << s1.use_count() << "\n";  // 2
    }                                      // s2 析构，计数 -1

    std::cout << "  s2 出作用域后计数 = " << s1.use_count() << "\n";   // 1
    // 函数结束，最后一个 shared_ptr 消失，计数归零，animal(10) 才析构
}

// ---------- 3. weak_ptr：不拥有，只观察 ----------
void demoWeak() {
    std::cout << "--- weak_ptr ---\n";

    std::shared_ptr<animal> s = std::make_shared<animal>(20);
    std::weak_ptr<animal> w = s;              // 观察者，不增加引用计数
    std::cout << "  s 计数 = " << s.use_count() << "\n";   // 仍是 1

    // lock()：对象还活着就临时提升为 shared_ptr，否则返回空指针
    if (std::shared_ptr<animal> locked = w.lock()) {
        std::cout << "  lock() 成功，age = " << locked->age << "\n";
    }

    s.reset();                                // 释放最后一个持有者
    std::cout << "  s 释放后 w 是否过期 = " << (w.expired() ? "是" : "否") << "\n";
    // 此处不能直接 w->age，必须 lock() 后判空
}

// ---------- 4. 三个常见坑（注释保留，不实际执行）----------
// 坑一：同一个裸指针交给两个 shared_ptr，两套独立计数，最后 double free
//   animal* p = new animal(30);
//   std::shared_ptr<animal> a(p), b(p);                    // ❌
//
// 坑二：两个对象用 shared_ptr 互相持有，计数永远不归零，内存泄漏
//   解决：把其中一边的成员换成 weak_ptr
//
// 坑三：已经托管后还手动 delete，或 delete p.get()，等于释放两次

int main() {
    demoUnique();
    demoShared();
    demoWeak();

    std::cout << "--- main 结束，观察上面的析构顺序 ---\n";
    return 0;
}
