/*
mutable 测试：mutable 与 const 一起使用

1. const 成员函数默认不能修改成员变量
2. mutable 成员：允许在 const 成员函数里修改
3. 典型用途：查询统计、惰性缓存（逻辑 const）
4. const 方法里加锁：mutable std::mutex
5. mutable lambda：修改值捕获的副本

编译：g++ -std=c++17 -Wall -Wextra -pthread mutable_test.cpp -o mutable_test
*/
#include <iostream>
#include <mutex>
#include <string>
#include <utility>

void section(const char* title) {
    std::cout << "\n=== " << title << " ===" << std::endl;
}

class Report {
    std::string m_title;

    // mutable：允许在 const 成员函数里修改这些成员
    // 它们只影响“统计/缓存”，不影响报告内容本身，属于逻辑 const
    mutable int m_query_count = 0;
    mutable bool m_cache_ready = false;
    mutable std::string m_cache;

public:
    explicit Report(std::string title) : m_title(std::move(title)) {}

    // const 成员函数：对外承诺“不改变报告内容”
    const std::string& title() const {
        ++m_query_count;  // 没有 mutable 这一行编译不过
        return m_title;
    }

    // 惰性缓存：第一次调用才生成，之后直接返回缓存
    const std::string& summary() const {
        ++m_query_count;
        if (!m_cache_ready) {
            m_cache = "[摘要] " + m_title;
            m_cache_ready = true;
        }
        return m_cache;
    }

    int queryCount() const { return m_query_count; }
};

// const 方法里加锁：mutex 必须声明为 mutable，因为 lock() 不是 const 函数
class SafeCounter {
    mutable std::mutex m_mutex;
    mutable int m_count = 0;

public:
    void hit() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        ++m_count;
    }

    int count() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_count;
    }
};

int main() {
    // ---------------- 1. const 对象 + mutable ----------------
    section("1. const 对象 + mutable");
    {
        const Report r("C++ 学习笔记");  // const 对象只能调用 const 成员函数

        std::cout << "title: " << r.title() << std::endl;
        std::cout << "summary 第一次: " << r.summary() << std::endl;
        std::cout << "summary 第二次: " << r.summary() << std::endl;  // 命中缓存
        std::cout << "查询次数: " << r.queryCount() << std::endl;

        // 反例（把 m_query_count 前面的 mutable 去掉就会编译失败）：
        // error: increment of member 'm_query_count' in read-only object
        //       ++m_query_count;
    }

    // ---------------- 2. const 方法里加锁 ----------------
    section("2. const 方法里加锁");
    {
        const SafeCounter counter;
        counter.hit();
        counter.hit();
        counter.hit();
        std::cout << "计数: " << counter.count() << std::endl;
    }

    // ---------------- 3. mutable lambda ----------------
    section("3. mutable lambda");
    {
        // 值捕获的副本默认只读，加 mutable 后 operator() 变成非 const，副本可改
        auto counter = [n = 0]() mutable { return ++n; };
        std::cout << "三次调用: " << counter() << ' ' << counter() << ' ' << counter() << std::endl;

        // 没有 mutable 时，下面这种写法编译失败：
        // auto bad = [n = 0]() { return ++n; };  // error: cannot assign to a variable captured by copy
    }

    return 0;
}
