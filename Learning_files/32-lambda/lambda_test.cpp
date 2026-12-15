/*
Lambda 表达式测试

1. 基本语法与立即调用
2. 捕获列表：值捕获 / 引用捕获 / mutable / [=] / [&]
3. 初始化捕获（C++14）：移动捕获 unique_ptr
4. 泛型 lambda：auto 参数
5. 作为算法参数：sort / for_each / count_if
6. std::function 存储与递归 lambda
7. 捕获 this
8. 返回值与生命周期

编译：g++ -std=c++17 -Wall -Wextra lambda_test.cpp -o lambda_test
*/
#include <algorithm>
#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

void section(const char* title) {
    std::cout << "\n=== " << title << " ===" << std::endl;
}

// 返回 lambda：按值捕获 n 才是安全的
auto makeAdder(int n) {
    return [n](int x) { return x + n; };
}

class Counter {
    int m_count = 0;

public:
    void add(int n) {
        // 捕获 this 才能访问成员变量
        auto f = [this, n] { m_count += n; };
        f();
    }
    int get() const { return m_count; }
};

int main() {
    // ---------------- 1. 基本语法 ----------------
    section("1. 基本语法");
    {
        // 完整形式：[捕获列表](参数) -> 返回类型 { 函数体 }，返回类型通常可省略
        auto add = [](int a, int b) { return a + b; };
        std::cout << "add(3, 4) = " << add(3, 4) << std::endl;

        auto greet = [] { std::cout << "hello lambda" << std::endl; };
        greet();

        // 定义后立刻调用
        std::cout << "立即调用 (5 * 5) = " << [](int x) { return x * x; }(5) << std::endl;
    }

    // ---------------- 2. 捕获列表 ----------------
    section("2. 捕获列表");
    {
        int base = 10;

        // 值捕获：拷贝一份副本，之后外部怎么改都不影响 lambda
        auto byValue = [base](int x) { return base + x; };
        base = 20;
        std::cout << "值捕获 byValue(1) = " << byValue(1) << "（捕获时的 base 是 10）" << std::endl;

        // 引用捕获：直接读写外部变量
        auto byRef = [&base](int x) { base += x; };
        byRef(5);
        std::cout << "引用捕获后 base = " << base << std::endl;

        // 值捕获的副本默认只读，想改要加 mutable；改的仍是副本
        auto mutableValue = [base]() mutable {
            base += 1;
            return base;
        };
        std::cout << "mutable 两次: " << mutableValue() << ", " << mutableValue()
                  << "；外部 base 仍是 " << base << std::endl;

        int a = 1, b = 2;
        auto allByValue = [=] { return a + b; };   // 全部按值捕获
        auto allByRef = [&] { a += 10; b += 10; }; // 全部按引用捕获
        allByRef();
        std::cout << "[=] 求和 = " << allByValue() << "；[&] 修改后 a=" << a << ", b=" << b << std::endl;
    }

    // ---------------- 3. 初始化捕获 ----------------
    section("3. 初始化捕获（C++14）");
    {
        auto square = [n = 7] { return n * n; };   // 相当于在 lambda 内部新建变量 n
        std::cout << "square() = " << square() << std::endl;

        // 移动捕获：把 unique_ptr 的所有权转移进 lambda
        auto owned = [p = std::make_unique<int>(42)] { return *p; };
        std::cout << "移动捕获: " << owned() << std::endl;
    }

    // ---------------- 4. 泛型 lambda ----------------
    section("4. 泛型 lambda（auto 参数）");
    {
        auto print = [](const auto& v) { std::cout << v << ' '; };
        print(1);
        print(2.5);
        print(std::string("hi"));
        std::cout << std::endl;

        auto twice = [](auto x) { return x + x; };
        std::cout << "twice(21) = " << twice(21)
                  << ", twice(\"ab\") = " << twice(std::string("ab")) << std::endl;
    }

    // ---------------- 5. 作为算法参数 ----------------
    section("5. 作为算法参数");
    {
        std::vector<int> nums{5, 2, 8, 1, 9};

        std::sort(nums.begin(), nums.end(), [](int x, int y) { return x > y; });  // 按降序排
        std::cout << "降序: ";
        std::for_each(nums.begin(), nums.end(), [](int v) { std::cout << v << ' '; });
        std::cout << std::endl;

        int threshold = 6;
        auto cnt = std::count_if(nums.begin(), nums.end(),
                                 [threshold](int v) { return v > threshold; });
        std::cout << "大于 " << threshold << " 的个数: " << cnt << std::endl;
    }

    // ---------------- 6. std::function 与递归 ----------------
    section("6. std::function 与递归");
    {
        std::function<int(int)> fn = [](int x) { return x * 2; };
        std::cout << "fn(21) = " << fn(21) << std::endl;

        // lambda 内部调用自身：需要一个 std::function 承接
        std::function<int(int)> fact;
        fact = [&fact](int n) { return n <= 1 ? 1 : n * fact(n - 1); };
        std::cout << "5! = " << fact(5) << std::endl;
    }

    // ---------------- 7. 捕获 this ----------------
    section("7. 捕获 this");
    {
        Counter c;
        c.add(3);
        c.add(4);
        std::cout << "Counter = " << c.get() << std::endl;
    }

    // ---------------- 8. 返回值与生命周期 ----------------
    section("8. 返回值与生命周期");
    {
        auto add10 = makeAdder(10);
        std::cout << "add10(5) = " << add10(5) << std::endl;
        // 注意：如果 makeAdder 返回 [&n] 引用捕获，n 在函数结束时就销毁了，
        // 之后再调用 add10 就是悬垂引用（未定义行为）。
    }

    return 0;
}
