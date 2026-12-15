/*
练习：
定义一个类模板 Order <主食, 饮料> 用来打印套餐信息：
1.主模板：任意主食+任意饮料，输出 普通套餐：主食, 饮料
2.全特化：指定套餐：Order<汉堡, 可乐>，输出 经典套餐：汉堡, 可乐
3.偏特化：主食固定是汉堡，饮料任意，输出：汉堡套餐，饮料任选
*/
#include <iostream>
#include <string>

// 食材类型：参与模板匹配的是“类型”，名字只是类型内部携带的显示文本
class Hamberger {
    const std::string m_hamberger;

public:
    Hamberger(std::string name = "汉堡") : m_hamberger(name) {}  // 默认名字就是汉堡
    std::string getHamberger() const { return m_hamberger; }
};

class Drink {
    const std::string m_drink;

public:
    Drink(std::string name = "饮料") : m_drink(name) {}
    std::string getDrink() const { return m_drink; }
};

// 新增可乐类型：全特化必须有一个具体类型来“写死”第 2 个实参
class Cola {
    const std::string m_name;

public:
    Cola(std::string name = "可乐") : m_name(name) {}
    std::string getCola() const { return m_name; }
};

// 统一打印接口：主模板和偏特化都能直接 << 任意食材
std::ostream& operator<<(std::ostream& os, const Hamberger& h) { return os << h.getHamberger(); }
std::ostream& operator<<(std::ostream& os, const Drink& d) { return os << d.getDrink(); }
std::ostream& operator<<(std::ostream& os, const Cola& c) { return os << c.getCola(); }

// 1. 主模板：兜底版本，没被特化覆盖的组合都走它
template <typename T1, typename T2>
class Order {
    T1 m_main_food;
    T2 m_drink;

public:
    Order() = default;
    Order(T1 food, T2 drink) : m_main_food(food), m_drink(drink) {}  // 形参改名，避免与成员同名
    void printMenu() const {
        std::cout << "普通套餐：" << m_main_food << ", " << m_drink << std::endl;
    }
};

// 3. 偏特化：第 1 个实参固定为 Hamberger，第 2 个保留为模板参数
template <typename T2>
class Order<Hamberger, T2> {
    Hamberger m_main_food;
    T2 m_drink;

public:
    Order() = default;
    Order(Hamberger food, T2 drink) : m_main_food(food), m_drink(drink) {}
    void printMenu() const {
        std::cout << "汉堡套餐，饮料任选：" << m_drink << std::endl;
    }
};

// 2. 全特化：两个实参都写死，模板参数表必须为空 <>
template <>
class Order<Hamberger, Cola> {
    Hamberger m_main_food;
    Cola m_drink;

public:
    Order() = default;
    Order(Hamberger food, Cola drink) : m_main_food(food), m_drink(drink) {}
    void printMenu() const {
        std::cout << "经典套餐：" << m_main_food << ", " << m_drink << std::endl;
    }
};

int main() {
    // 三种分发各测一次，全部用栈对象，避免 new/delete 造成泄漏
    Order<std::string, Drink> a("披萨", Drink("果汁"));            // 主模板
    Order<Hamberger, Drink> b(Hamberger("汉堡"), Drink("牛奶"));   // 偏特化
    Order<Hamberger, Cola> c(Hamberger("汉堡"), Cola("可乐"));     // 全特化

    a.printMenu();
    b.printMenu();
    c.printMenu();
}
