/*
练习:
    设计一个菱形继承结构:
        o基类:Menultem
        o中间类:HotFood、ColdFood(都继承自Menultem)
        o 派生类:MixedPlatter (同时继承 HotFood 和 ColdFood)
    使用虚拟继承解决菱形继承问题

两个 virtual 各管一件事，不要混:
    1. 继承列表里的 virtual（class HotFood : public virtual Menultem）
       → 管"基类子对象存几份"，编译期决定，影响内存布局
    2. 函数声明前的 virtual（virtual void showDishes() = 0）
       → 管"运行时调哪个版本"，也就是多态
*/

#include <iostream>
#include <string>

class Menultem {
    protected:
    // 只有这两个才是真正共享的数据：一盘菜只有一个名字、一个价格
    // 辣度归热菜、份量归凉菜，不该放到这里来
    int price;
    std::string name;

    public:
    // 故意不提供默认构造：虚基类必须由最派生类显式初始化
    Menultem (int price, const std::string& name) : price(price), name(name) {}
    virtual ~Menultem () {}

    // 纯虚函数必须是虚函数，这里的 virtual 不是为了共享内存，而是为了多态
    virtual void showDishes () const = 0;
    virtual void edit_taste (int pungency_degree, int capacity) = 0;

    // 抽象类可以有普通成员函数，供所有派生类共用，这就是"真共享"的一部分
    void showBaseInfo () const {
        std::cout << name << " ￥" << price;
    }
};

class HotFood : public virtual Menultem {
    protected:
       int pungency_degree;   // 辣度只属于热菜

    public:
    // 为什么这里也要接收 price/name？因为虚基类由最派生类初始化，
    // 而 HotFood 自己也有可能被单独实例化（那时它自己就是最派生类），
    // 所以它的构造函数必须具备初始化 Menultem 的能力
    HotFood (int price, const std::string& name, int pungency_degree)
        : Menultem(price, name), pungency_degree(pungency_degree) {}

    void showDishes () const override {
        showBaseInfo();
        std::cout << " 辣度 " << pungency_degree << std::endl;
    }

    void edit_taste (int pungency_degree, int) override {
        this->pungency_degree = pungency_degree;
    }
};

class ColdFood : public virtual Menultem {
    protected:
    int capacity;   // 份量只属于凉菜

    public:
    ColdFood (int price, const std::string& name, int capacity)
        : Menultem(price, name), capacity(capacity) {}

    void showDishes () const override {
        showBaseInfo();
        std::cout << " 份量 " << capacity << std::endl;
    }

    void edit_taste (int, int capacity) override {
        this->capacity = capacity;
    }
};

// 派生类:MixedPlatter (同时继承 HotFood 和 ColdFood)
class MixedPlatter : public HotFood, public ColdFood {
    public:
    // 虚基类只能由最派生类初始化：
    // 就算 HotFood、ColdFood 的初始化列表里写了 Menultem(...)，也会被直接忽略
    // 注意 Menultem(...) 只写在这里才真正生效；
    // 下面传给 HotFood/ColdFood 的 price、name 会被它们忽略，因为虚基类已经由这里初始化过了
    MixedPlatter (int price, const std::string& name, int pungency_degree, int capacity)
        : Menultem(price, name),
          HotFood(price, name, pungency_degree),
          ColdFood(price, name, capacity) {}

    void showDishes () const override {
        showBaseInfo();
        std::cout << " 热点 " << pungency_degree << "，凉菜 " << capacity << std::endl;
    }

    void edit_taste (int pungency_degree, int capacity) override {
        this->pungency_degree = pungency_degree;
        this->capacity = capacity;
    }
};

int main(){
    MixedPlatter good_dish(58, "招牌拼盘", 50, 80);
    MixedPlatter platter1(32, "小份拼盘", 10, 20);

    // 这一行能写出来，靠的就是继承列表里的 virtual：
    //   去掉 virtual → error: 'Menultem' is an ambiguous base of 'MixedPlatter'
    //   去掉 public  → error: 'Menultem' is an inaccessible base of 'MixedPlatter'
    Menultem* my_menu[2] = {&good_dish, &platter1};

    std::cout << "===== 1. 多态：同一个写法，各出各的结果 =====" << std::endl;
    for (int i = 0; i < 2; ++i) {
        my_menu[i]->showDishes();   // 静态类型都是 Menultem*，实际执行各自重写的版本
    }

    std::cout << std::endl << "===== 2. 共享：两条路摸到同一份 Menultem =====" << std::endl;
    // static_cast 动态投影
    Menultem* from_hot  = static_cast<HotFood*>(&good_dish);
    Menultem* from_cold = static_cast<ColdFood*>(&good_dish);
    std::cout << "从 HotFood 那条路:  " << from_hot  << std::endl;
    std::cout << "从 ColdFood 那条路: " << from_cold << std::endl;
    std::cout << (from_hot == from_cold ? "同一份 Menultem 子对象" : "两份不同的 Menultem") << std::endl;

    std::cout << std::endl << "===== 3. 改一次，两条路同时看到 =====" << std::endl;
    from_hot->edit_taste(99, 66);   // 顺着 HotFood 那条路调用虚函数
    std::cout << "从 ColdFood 那条路读: ";
    from_cold->showDishes();

    return 0;
}
