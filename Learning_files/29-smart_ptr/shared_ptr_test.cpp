#include <memory>
#include <iostream>
#include <string>
#include <utility>

class animal{
    public:
        inline static std::string name = "animal";
        const int age;
        virtual ~animal() { std::cout << "animal is deconstructed!" << std::endl; }
    explicit animal(int age): age(age) {}
};

class cat : public animal{
    public:
        explicit cat(int age): animal(age) {}
        ~cat() { std::cout << "cat is deconstructed!" << std::endl; }
};

// ---------- 1. 循环引用：两边都用 shared_ptr（不用 weak_ptr）会泄漏 ----------
class person {
public:
    std::string m_name;
    std::shared_ptr<person> m_friend;   // 强引用“朋友”

    explicit person(std::string name) : m_name(std::move(name)) {
        std::cout << "[构造] " << m_name << std::endl;
    }
    ~person() {
        std::cout << "[析构] " << m_name << std::endl;
    }
};

void circularLeak() {
    std::cout << "--- 循环引用（会泄漏）---" << std::endl;
    std::shared_ptr<person> xiaoming = std::make_shared<person>("小明");
    std::shared_ptr<person> xiaohong = std::make_shared<person>("小红");

    xiaoming->m_friend = xiaohong;   // 小明强引用小红，计数变成 2
    xiaohong->m_friend = xiaoming;   // 小红强引用小明，计数变成 2

    std::cout << "小明 计数 = " << xiaoming.use_count() << std::endl;   // 2
    std::cout << "小红 计数 = " << xiaohong.use_count() << std::endl;   // 2
    // 函数结束时局部 shared_ptr 析构，计数只从 2 降到 1，
    // 对方成员里还留着一份强引用 → 永远不归零 → 两人都不会析构
}

void normalCase() {
    std::cout << "--- 正常情况对照 ---" << std::endl;
    std::shared_ptr<person> solo = std::make_shared<person>("独行侠");
}   // solo 析构，计数归零，立刻打印 [析构] 独行侠

// ---------- 2. 用 weak_ptr 打破循环 ----------
class person_weak {
public:
    std::string m_name;
    std::weak_ptr<person_weak> m_friend;   // 只观察，不增加强计数

    explicit person_weak(std::string name) : m_name(std::move(name)) {
        std::cout << "[构造] " << m_name << std::endl;
    }
    ~person_weak() {
        std::cout << "[析构] " << m_name << std::endl;
    }

    void setFriend(const std::shared_ptr<person_weak> &f) { m_friend = f; }

    // weak_ptr 不能直接 -> 访问，必须先 lock() 提升成 shared_ptr
    std::string friendName() const {
        if (std::shared_ptr<person_weak> f = m_friend.lock()) {
            return f->m_name;
        }
        return "（朋友已释放）";
    }
};

void weakFix() {
    std::cout << "--- weak_ptr 打破循环 ---" << std::endl;
    std::shared_ptr<person_weak> xiaoming = std::make_shared<person_weak>("小明");
    std::shared_ptr<person_weak> xiaohong = std::make_shared<person_weak>("小红");

    xiaoming->setFriend(xiaohong);   // 只增加弱计数，强计数仍是 1
    xiaohong->setFriend(xiaoming);

    std::cout << "小明 计数 = " << xiaoming.use_count() << std::endl;   // 1
    std::cout << "小红 计数 = " << xiaohong.use_count() << std::endl;   // 1
    std::cout << "小明的朋友 = " << xiaoming->friendName() << std::endl;
}   // 两个局部 shared_ptr 析构 → 计数归零 → 两人都正常析构

int main(){
    std::shared_ptr<animal> a(std::make_shared<animal>(1));
    std::cout << a.use_count() << std::endl;
    // 可以拷贝 shared_ptr 会增加引用计数 
    std::shared_ptr<animal> c = a; // a的构造没有explicit就可以这样
    std::shared_ptr<animal> d(c);
    std::printf("%p %p\n", a->name.c_str(), c->name.c_str());
    std::cout << c.use_count() << std::endl;

    // 智能指针不可以相互赋值，否则资源会漏释放，引入weak_ptr
    circularLeak();   // 两边都 shared_ptr：不析构，泄漏
    normalCase();     // 对照：正常析构
    weakFix();        // 一边换成 weak_ptr：正常析构
}
