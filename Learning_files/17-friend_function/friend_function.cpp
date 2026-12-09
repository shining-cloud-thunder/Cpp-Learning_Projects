#include <iostream>
#include <ostream>  // 提供 operator<<(ostream&, double) 等标准重载

// 复数类：用重载的 << / >> 支持直接输入输出
class Complex{
    private:
    double real;  
    double imag;  

    public:
    Complex(double r, double i): real(r), imag(i) {}
    Complex(): real(0), imag(0) {}

    // friend 声明：允许下面的非成员函数访问 private 成员 real/imag
    // 这里必须写成非成员函数，因为 a << b 会被改写成 operator<<(a, b)，
    // 若写成成员函数，调用形式就成了 c << cout，流跑到右边去了，不符合习惯
    friend std::ostream &operator << (std::ostream &os, const Complex &c);
};

// 重载 << ：让 Complex 能像内置类型一样用 std::cout << c 输出
// operator<<         —— 函数名整体就是这四个字母 + 两个符号
// std::ostream &os   —— 形参名 os（output stream），是流的引用
// const Complex &c   —— 要输出的对象，用引用避免拷贝，const 表示不修改它
std::ostream &operator << (std::ostream &os, const Complex &c) {
    // os 在调用时绑定到 std::cout 本身（不是副本）
    // 这里 c.real 是 double，所以走的是标准库的 operator<<(ostream&, double)，
    // 不是正在定义的这个函数，不会递归
    os << c.real << " + " << c.imag << "i";
    // 返回同一个流，才能支持链式写法 cout << c << endl
    return os;
}

// 重载 >> ：支持 std::cin >> c 直接读入复数
// 注意 c 不能加 const，因为要往对象里写数据
std::istream &operator >> (std::istream &is, Complex &c) {
    double r, i;
    is >> r >> i;      // 先读入两个 double
    c = Complex(r, i); // 再用读到的值重新构造并赋值给 c
    return is;         // 同样返回流引用，支持链式输入
}

int main(){
    // Complex c(1, 2);
    // std::cout << c << std::endl;  // 调用重载的 <<，输出 "1 + 2i"
    //   // 默认构造，此时为 0 + 0i
    // Complex c2;
    // std::cin >> c2;   // 调用重载的 >>，按 "实部 虚部" 的格式输入
    // std::cout << c2 << std::endl;

    std::istream &haha = std::cin;
    std::ostream &haha2 = std::cout;
    int i;
    haha >> i;
    haha2 << i;
    return 0;
}
