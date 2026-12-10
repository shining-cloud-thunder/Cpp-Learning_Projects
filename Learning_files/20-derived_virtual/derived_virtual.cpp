#include <iostream>

/*
虚拟继承（virtual inheritance）

解决的问题：菱形继承里，同一个祖父类会被复制成多份。

        Grand
       /     \
      f1     f2
       \     /
       child

非虚拟继承：child 里有两份 Grand 子对象
    → 访问 Grand 成员二义：c.g 不知道该用哪一份
    → Grand* p = &c 二义：转化有两条路可选，多态指针直接失效
    → 两份状态各写各的，容易出现"改了这边那边没变"

虚拟继承：f1、f2 都写 virtual 继承 Grand，child 里只保留一份
    → 二义消失，Grand* p = &c 合法
    → 代价：每个中间类多一个虚基类指针，sizeof 反而变大，不是"节约资源"
    → 规则：虚基类由最派生类（child）直接初始化，f1、f2 说了不算

注意：继承列表里的 virtual 表示"这份基类子对象可以共享"，
      和虚函数的 virtual（运行时动态绑定）完全是两回事。
*/

// ========================= 第一组：非虚拟继承 =========================
namespace nv {

class Grand {
    public:
    int g = 0;   // 专门放个成员变量，用来观察"内存里到底有几份"
    virtual void show() const = 0;
    virtual ~Grand() {}
};

class f1 : public Grand {   // 普通继承：Grand 各存一份
    protected:
    int a;

    public:
    f1(int a) : a(a) {}
    void show() const override {
        std::cout << "f1: " << a << std::endl;
    }
};

class f2 : public Grand {   // 普通继承：Grand 各存一份
    protected:
    int b;

    public:
    f2(int b) : b(b) {}
    void show() const override {
        std::cout << "f2: " << b << std::endl;
    }
};

class child : public f1, public f2 {
    public:
    // 非虚拟继承下，Grand 由 f1、f2 各自构造，child 不用管
    child(int a, int b) : f1(a), f2(b) {}

    // a、b 是父类的 protected 成员，派生类可以访问
    void show() const override {
        std::cout << "child: " << a << " " << b << std::endl;
    }
};

}  // namespace nv

// ========================= 第二组：虚拟继承 =========================
namespace vi {

class Grand {
    public:
    int g = 0;
    virtual void show() const = 0;
    virtual ~Grand() {}
};

class f1 : virtual public Grand {   // 关键差别：多了 virtual
    protected:
    int a;

    public:
    f1(int a) : a(a) {}
    void show() const override {
        std::cout << "f1: " << a << std::endl;
    }
};

class f2 : virtual public Grand {   // 关键差别：多了 virtual
    protected:
    int b;

    public:
    f2(int b) : b(b) {}
    void show() const override {
        std::cout << "f2: " << b << std::endl;
    }
};

class child : public f1, public f2 {
    public:
    // 虚基类只能由最派生类直接初始化，所以这里要单独写 Grand()
    // 就算写了 f1(a) 里也想初始化 Grand，也被忽略
    child(int a, int b) : Grand(), f1(a), f2(b) {}

    void show() const override {
        std::cout << "child: " << a << " " << b << std::endl;
    }
};

}  // namespace vi

int main() {
    // ---------------- 非虚拟继承 ----------------
    std::cout << "===== 非虚拟继承 =====" << std::endl;
    {
        nv::child c(1, 2);
        std::cout << "sizeof(nv::child) = " << sizeof(c) << std::endl;

        // 沿着 f1 这条路找 Grand，再沿着 f2 这条路找一次
        // static_cast 在这里是"指定走哪条路"：先把 child* 转成 f1*，再自动向上转成 Grand*
        // 不写它直接 Grand* p = &c 就会二义，因为 f1、f2 两条路都能到 Grand
        nv::Grand* p1 = static_cast<nv::f1*>(&c);
        nv::Grand* p2 = static_cast<nv::f2*>(&c);

        std::cout << "f1 路径上的 g 地址: " << &p1->g << std::endl;
        std::cout << "f2 路径上的 g 地址: " << &p2->g << std::endl;
        std::cout << "两个地址是否相同: " << (&p1->g == &p2->g ? "相同" : "不同") << std::endl;

        // 分别写不同的值：如果真是两份，它们互不影响
        p1->g = 100;
        p2->g = 200;
        std::cout << "分别写入 100 和 200 之后: p1->g=" << p1->g << ", p2->g=" << p2->g << std::endl;

        // 下面两行在非虚拟继承下编译不过，想去验证就把注释去掉：
        // c.g = 1;             // error: request for member 'g' is ambiguous
        // nv::Grand* p = &c;   // error: 'Grand' is an ambiguous base of 'child'
        std::cout << std::endl;
    }

    // ---------------- 虚拟继承 ----------------
    std::cout << "===== 虚拟继承 =====" << std::endl;
    {
        vi::child c(1, 2);
        std::cout << "sizeof(vi::child) = " << sizeof(c) << std::endl;
        std::cout << "（注意：虚拟继承反而更大，多出来的是虚基类指针）" << std::endl;

        // 同样沿着两条路找 Grand
        // 虚拟继承下没有二义问题，写 static_cast 只是把"从 f1 走"这个意图写明，方便对照上一组
        vi::Grand* p1 = static_cast<vi::f1*>(&c);
        vi::Grand* p2 = static_cast<vi::f2*>(&c);

        std::cout << "f1 路径上的 g 地址: " << &p1->g << std::endl;
        std::cout << "f2 路径上的 g 地址: " << &p2->g << std::endl;
        std::cout << "两个地址是否相同: " << (&p1->g == &p2->g ? "相同" : "不同") << std::endl;

        p1->g = 100;
        p2->g = 200;   // 写着是 p2，其实改的是同一份
        std::cout << "分别写入 100 和 200 之后: p1->g=" << p1->g << ", p2->g=" << p2->g << std::endl;

        // 虚拟继承下这个转换是合法的，多态指针不会断
        vi::Grand* p = &c;
        std::cout << "Grand* p = &c 合法，p->show() 输出: ";
        p->show();
    }

    return 0;
}
