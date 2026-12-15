/*
类型转换测试：static_cast / dynamic_cast / const_cast / reinterpret_cast

编译：g++ -std=c++17 -Wall -Wextra type_transform_test.cpp -o type_transform_test
*/
#include <cstdint>
#include <iostream>
#include <typeinfo>   // std::bad_cast

// 有虚函数的类才是“多态类型”，dynamic_cast 只能用在多态类型上
class Base {
public:
    virtual ~Base() = default;
    virtual void whoAmI() const { std::cout << "我是 Base" << std::endl; }
};

class Derived : public Base {
public:
    void whoAmI() const override { std::cout << "我是 Derived" << std::endl; }
    void derivedOnly() const { std::cout << "只有 Derived 才有的接口" << std::endl; }
};

// 与 Derived 平级的另一个派生类，用来演示 dynamic_cast 失败
class Other : public Base {
public:
    void whoAmI() const override { std::cout << "我是 Other" << std::endl; }
};

// 模拟一个历史遗留接口：形参没有 const，但函数内部只读
void legacyPrint(int* p) {
    std::cout << "旧接口收到: " << *p << std::endl;
}

void section(const char* title) {
    std::cout << "\n=== " << title << " ===" << std::endl;
}

int main() {
    // ---------------- 1. static_cast：编译期检查，不做运行期校验 ----------------
    section("1. static_cast");
    {
        int i = 42;
        double d = static_cast<double>(i);   // 数值类型之间转换
        int t = static_cast<int>(3.99);      // 浮点转整型：直接截断
        std::cout << "int -> double: " << d << std::endl;
        std::cout << "double -> int: " << t << "（截断，不是四舍五入）" << std::endl;

        Derived derived;
        Base* up = static_cast<Base*>(&derived);   // 上行转换：永远安全
        up->whoAmI();

        // 下行转换：编译器不检查，转换结果是否正确由程序员保证
        Derived* down = static_cast<Derived*>(up);
        down->derivedOnly();

        Base base;
        Derived* bad = static_cast<Derived*>(&base);   // 编译通过，但对象根本不是 Derived
        std::cout << "错误的 static_cast 指针非空: " << (bad != nullptr)
                  << "（解引用属于未定义行为，这里不解引用）" << std::endl;
    }

    // ---------------- 2. dynamic_cast：运行期检查，失败返回 nullptr / 抛异常 ----------------
    section("2. dynamic_cast");
    {
        Derived derived;
        Other other;

        // 指针形式：成功返回有效指针
        Base* p1 = &derived;
        if (Derived* d1 = dynamic_cast<Derived*>(p1)) {
            std::cout << "向下转换成功: ";
            d1->derivedOnly();
        } else {
            std::cout << "向下转换失败：返回 nullptr" << std::endl;
        }

        // 指针形式：类型不对时返回 nullptr，不会崩溃
        Base* p2 = &other;
        if (Derived* d2 = dynamic_cast<Derived*>(p2)) {
            d2->derivedOnly();
        } else {
            std::cout << "兄弟类型转换失败：返回 nullptr" << std::endl;
        }

        // 引用形式：没有“空引用”，失败时抛出 std::bad_cast
        try {
            Derived& r = dynamic_cast<Derived&>(*p2);
            (void)r;
        } catch (const std::bad_cast& e) {
            std::cout << "引用形式转换失败，抛出异常: " << e.what() << std::endl;
        }
    }

    // ---------------- 3. const_cast：只增删 const / volatile 限定 ----------------
    section("3. const_cast");
    {
        const int value = 42;
        // 常见用途：把 const 实参交给签名不理想的旧接口
        legacyPrint(const_cast<int*>(&value));

        // 注意：value 本身是 const 对象，通过转换后的指针写入是未定义行为
        // *const_cast<int*>(&value) = 100;   // 不要这样写

        // 反向：加 const 也可以
        int mutable_value = 7;
        const int* cp = const_cast<const int*>(&mutable_value);
        std::cout << "加上 const 后读取: " << *cp << std::endl;
    }

    // ---------------- 4. reinterpret_cast：按二进制位重新解释，最危险 ----------------
    section("4. reinterpret_cast");
    {
        std::uint32_t n = 0x41424344u;
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&n);

        std::cout << std::hex;
        std::cout << "0x" << n << " 的内存字节顺序: ";
        for (int k = 0; k < 4; ++k) {
            std::cout << static_cast<int>(bytes[k]) << (k == 3 ? '\n' : ' ');
        }

        // 指针 -> 整数 -> 指针：只保证转回来还是原地址，不保证其它语义
        std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(&n);
        std::cout << "指针转成整数地址: 0x" << addr << std::endl;
        std::uint32_t* back = reinterpret_cast<std::uint32_t*>(addr);
        std::cout << "转回指针再读出: 0x" << *back << std::dec << std::endl;
    }

    return 0;
}
