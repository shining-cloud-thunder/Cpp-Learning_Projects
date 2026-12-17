/*
移动语义（Move Semantics）测试

1. 左值 / 右值 / 右值引用
2. std::move 只是类型转换，本身不移动任何东西
3. 拷贝构造 vs 移动构造、拷贝赋值 vs 移动赋值
4. 被移动对象的状态：valid but unspecified
5. 容器中的移动：push_back / emplace_back
6. std::forward 完美转发

编译：g++ -std=c++17 -Wall -Wextra move_semantics_test.cpp -o move_semantics_test
*/
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

void section(const char* title) {
    std::cout << "\n=== " << title << " ===" << std::endl;
}

// 管理一块堆内存的类，用打印区分“拷贝”和“移动”
class Buffer {
    int* m_data = nullptr;
    std::size_t m_size = 0;

public:
    explicit Buffer(std::size_t size) : m_data(new int[size]), m_size(size) {
        std::fill(m_data, m_data + m_size, 0);
        std::cout << "[构造] size=" << m_size
                  << " data=" << static_cast<void*>(m_data) << std::endl;
    }

    ~Buffer() {
        if (m_data != nullptr) {
            std::cout << "[析构] data=" << static_cast<void*>(m_data) << std::endl;
        }
        delete[] m_data;
    }

    // 拷贝构造：重新申请内存并逐个复制，开销与元素数量成正比
    Buffer(const Buffer& other) : m_data(new int[other.m_size]), m_size(other.m_size) {
        std::copy(other.m_data, other.m_data + m_size, m_data);
        std::cout << "[拷贝构造] 深拷贝 " << m_size << " 个 int" << std::endl;
    }

    // 移动构造：直接偷走对方的指针，然后把对方置空
    // noexcept 很关键：vector 扩容时只有在“移动构造不抛异常”时才会用移动
    Buffer(Buffer&& other) noexcept : m_data(other.m_data), m_size(other.m_size) {
        other.m_data = nullptr;
        other.m_size = 0;
        std::cout << "[移动构造] 窃取指针 " << static_cast<void*>(m_data) << std::endl;
    }

    Buffer& operator=(const Buffer& other) {
        if (this != &other) {                       // 自赋值保护
            int* new_data = new int[other.m_size];  // 先申请新内存，异常安全
            std::copy(other.m_data, other.m_data + other.m_size, new_data);
            delete[] m_data;
            m_data = new_data;
            m_size = other.m_size;
            std::cout << "[拷贝赋值] 深拷贝 " << m_size << " 个 int" << std::endl;
        }
        return *this;
    }

    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] m_data;            // 先释放自己原有的资源
            m_data = other.m_data;      // 再接管对方的资源
            m_size = other.m_size;
            other.m_data = nullptr;     // 对方置空，避免重复释放
            other.m_size = 0;
            std::cout << "[移动赋值] 接管资源" << std::endl;
        }
        return *this;
    }

    std::size_t size() const { return m_size; }
};

// 完美转发用：两个重载，分别接收左值和右值
void consume(const std::string& s) {
    std::cout << "调用 consume(const string&): " << s << std::endl;
}

void consume(std::string&& s) {
    std::cout << "调用 consume(string&&): " << s << std::endl;
}

// T&& 在这里是“万能引用”：传左值时 T 推成 string&，传右值时 T 推成 string
template <typename T>
void relay(T&& arg) {
    consume(std::forward<T>(arg));  // forward 保持原来的值类别
}

int main() {
    // ---------------- 1. 左值与右值 ----------------
    section("1. 左值 / 右值 / 右值引用");
    {
        int a = 1;
        int& lref = a;             // 左值引用：绑定有名字的对象
        int&& rref = 42;           // 右值引用：绑定临时值，并延长其生命周期
        const int& cref = 42;      // const 左值引用也能绑右值（常引用）

        // int& bad = 42;          // 错误：非 const 左值引用不能绑定右值

        std::cout << "a=" << a << ", lref=" << lref
                  << ", rref=" << rref << ", cref=" << cref << std::endl;
    }

    // ---------------- 2. std::move 只是类型转换 ----------------
    section("2. std::move 只是 static_cast<T&&>");
    {
        std::string s = "hello";

        std::string&& r = std::move(s);   // 只是把 s 转成右值引用，没有搬任何数据
        (void)r;
        std::cout << "std::move 之后 s = \"" << s << "\"，长度 " << s.size() << std::endl;

        std::string t = std::move(s);     // 这里才真正调用移动构造
        std::cout << "构造 t 之后 s 长度 = " << s.size()
                  << "（内容被搬走，对象仍然有效）" << std::endl;
        std::cout << "t = \"" << t << "\"" << std::endl;
    }

    // ---------------- 3. 拷贝 vs 移动 ----------------
    section("3. 拷贝构造 / 移动构造 / 赋值");
    {
        Buffer b1(3);
        Buffer b2 = b1;                 // 左值：拷贝构造
        Buffer b3 = std::move(b1);      // 右值：移动构造（偷指针）

        std::cout << "移动后 b1.size() = " << b1.size()
                  << ", b3.size() = " << b3.size() << std::endl;

        Buffer b4(1);
        b4 = b2;                        // 拷贝赋值
        b4 = std::move(b3);             // 移动赋值
        std::cout << "移动后 b3.size() = " << b3.size()
                  << ", b4.size() = " << b4.size() << std::endl;
    }

    // ---------------- 4. 被移动对象的状态 ----------------
    section("4. 被移动对象仍然有效");
    {
        Buffer b(4);
        Buffer moved = std::move(b);
        // 被移动对象处于 valid but unspecified 状态：
        // 可以安全析构、可以重新赋值，但不要假设它的内容还是原来的
        std::cout << "被移动后 b.size() = " << b.size() << "（本实现置为 0）" << std::endl;
        std::cout << "接管后 moved.size() = " << moved.size() << std::endl;
    }

    // ---------------- 5. 容器中的移动 ----------------
    section("5. vector 的 push_back / emplace_back");
    {
        std::vector<Buffer> vec;
        vec.reserve(4);                       // 预留空间，避免扩容时的额外移动

        vec.push_back(Buffer(1));             // 临时对象：移动构造
        Buffer tmp(2);
        vec.push_back(std::move(tmp));        // 显式移动：之后不要再使用 tmp
        vec.emplace_back(3);                  // 原地构造：一次构造，连移动都省了

        std::cout << "容器大小: " << vec.size() << std::endl;
    }

    // ---------------- 6. 完美转发 ----------------
    section("6. std::forward 完美转发");
    {
        std::string name = "小明";
        relay(name);                  // 左值：T 推成 string&
        relay(std::string("小红"));   // 右值：T 推成 string
    }

    int&& a = 10;
    return 0;
}
