#include <cstring>   // strlen / strcpy
#include <iostream>

using namespace std;

class Buffer {
public:
    // explicit：禁止 const char* 隐式转成 Buffer，写 Buffer b = "hi"; 会编译失败
    explicit Buffer(const char* s) : len_(s ? std::strlen(s) : 0) {
        // s 为 nullptr 时按空串处理，后面就不用再特判
        const char* src = s ? s : "";
        data_ = new char[len_ + 1];   // +1 是给结尾 '\0' 留的位置
        std::strcpy(data_, src);      // 连 '\0' 一起拷贝
        std::cout << "[构造] this=" << this << " content=\"" << data_ << "\"\n";
    }

    // 拷贝构造：新对象自己申请一块内存，再拷内容，这就是深拷贝
    Buffer(const Buffer& other) : len_(other.len_) {
        data_ = new char[len_ + 1];
        std::strcpy(data_, other.data_);
        std::cout << "[拷贝构造] this=" << this << " <- " << &other << "\n";
    }

    // 拷贝赋值：两边对象都已经存在，要处理自赋值和旧资源释放
    Buffer& operator=(const Buffer& other) {
        std::cout << "[赋值] this=" << this << " <- " << &other << "\n";

        // ① 自赋值：直接返回，绝不能先 delete 自己的内存
        if (this == &other) {
            return *this;
        }

        // ② 先分配新内存并拷贝：new 可能抛异常，此时旧资源还完好
        char* new_data = new char[other.len_ + 1];
        std::strcpy(new_data, other.data_);

        // ③ 新内存准备好后再释放旧内存
        delete[] data_;

        // ④ 接管新内存
        data_ = new_data;
        len_ = other.len_;

        // ⑤ 返回 *this 的引用，a = b = c 才能成立
        return *this;
    }

    ~Buffer() {
        std::cout << "[析构] this=" << this
                  << " content=\"" << (data_ ? data_ : "") << "\"\n";
        delete[] data_;
    }

    // 调试用：打印对象地址、堆内存地址、长度和内容，用来证明深拷贝
    void print(const char* tag) const {
        std::cout << tag << " this=" << this
                  << " data_=" << static_cast<const void*>(data_)
                  << " len_=" << len_
                  << " content=\"" << (data_ ? data_ : "") << "\"\n";
    }

    size_t size() const { return len_; }

private:
    char* data_ = nullptr;
    size_t len_ = 0;   // 不含结尾 '\0'
};

int main() {
    std::cout << "--- 1. 拷贝赋值：深拷贝，地址不同、内容相同 ---\n";
    Buffer a("hello");
    Buffer b("world");
    a.print("a");
    b.print("b");
    b = a;
    b.print("b(after)");

    std::cout << "\n--- 2. 改 b 不影响 a ---\n";
    b = Buffer("changed");   // 用临时对象给 b 赋值
    a.print("a");
    b.print("b");

    std::cout << "\n--- 3. 自赋值 b = b 不崩 ---\n";
    Buffer& ref = b;   // 借一个引用，避免编译器报自赋值的警告
    b = ref;
    b.print("b");

    std::cout << "\n--- 4. 连续赋值 a = b = c，三者内容一致 ---\n";
    Buffer c("three");
    a = b = c;
    a.print("a");
    b.print("b");
    c.print("c");

    std::cout << "\n--- 5. 拷贝构造：新对象有自己的内存 ---\n";
    Buffer d = a;   // 正在创建 d，调用拷贝构造
    d.print("d");
    a.print("a");

    std::cout << "\n--- main 结束，对象按创建的相反顺序析构 ---\n";
    return 0;
}
