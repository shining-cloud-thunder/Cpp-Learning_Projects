/*
单继承和多继承 · 访问权限

访问控制有两套彼此独立的机制，别混在一起看：

【一、类内修饰符】写在类体里，决定成员的“出身权限”，即“谁能访问它”
    public:    本类 / 派生类 / 类外 都能访问
    protected: 本类 / 派生类 能访问，类外不行
    private:   只有本类（和友元）能访问
    注意：只影响“能否访问”，不影响存储、构造析构、拷贝行为。
          private 成员照样被继承进派生类对象，只是名字不可见。
    默认：class 默认 private 成员，struct 默认 public 成员。

【二、继承修饰符】写在继承列表里，决定“继承来的成员在子类里变成什么权限”
    规则：取更严格的那个（继承方式 vs 成员原权限）

                  public 继承    protected 继承   private 继承
    public        public         protected        private
    protected     protected      protected        private
    private       不可访问       不可访问         不可访问

    只降不升，所以 private 成员与继承方式无关，任何方式都不可直接访问。
    默认：class 默认 private 继承，struct 默认 public 继承。

【语法】class 子类 : 继承方式 父类 { };

【一句话】类内修饰定“出身”，继承修饰定“续传”，最终权限是两者叠加的结果。
*/

#include <iostream>

// ---------------- 第一层：类内修饰，给每个成员定“出身权限” ----------------
class Base{
    public:
        int a = 10;     // public   ：本类、派生类、main 都能访问
    protected:
        int b = 20;     // protected：本类、派生类能访问，main 不行
    private:
        int c = 30;     // private  ：只有 Base 自己（和友元）能访问
};
// 这三个修饰符只改“访问权限”，不改内存布局：
// a、b、c 都会被子类继承进对象里，只是能不能用名字访问到另说。

// ---------------- 第二层：继承修饰，决定继承来的成员降不降级 ----------------
class DerivedPub : public Base{
    void show(){
        std::cout << a << std::endl;
        std::cout << b << std::endl;
    }
    // public 继承：a 保持 public，b 保持 protected（权限不变）
    // → 所以 main 里 d1.a 是合法的
};

class DerivedProt : protected Base{
    void show(){
        std::cout << a << std::endl;
        std::cout << b << std::endl;
    }
    // protected 继承：a、b 都降为 protected
    // → 即使 a 原本是 public，main 里 d2.a 也不合法了
    //
    // protected 的合法用法：只能在派生类自己的成员函数里访问
    // void show(){ std::cout << b << std::endl; }   // 合法，b 是 protected
};

class DerivedPriv : private Base{
    // private 继承：a、b 都降为 private
    // → 只有 DerivedPriv 自己的成员函数能用，连 DerivedPriv 的子类都不行
    //
};
// 无论哪种继承方式，Base::c 都不可访问：
// 继承修饰只能“收紧”权限，不能把 private “放开”。

int main(){
    DerivedPub  d1;
    DerivedProt d2;
    DerivedPriv d3;

    // ✅ public 成员 + public 继承 → 最终仍是 public，类外可访问
    std::cout << d1.a << std::endl;

    // ❌ b 是 protected，protected 继承后仍是 protected；main 在类外，没有权限
    //    报错：'int Base::b' is protected within this context
    // std::cout << d2.b << std::endl;

    // ❌ c 是 Base 的 private，任何继承方式都不可访问，连子类内部都不行
    //    报错：'int Base::c' is private within this context
    // std::cout << d3.c << std::endl;

    return 0;
}
