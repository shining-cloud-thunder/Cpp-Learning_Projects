// 练习:
// 创建菜品动态数组，赋值相关菜品，并使用auto+for遍历打印。
#include <iostream>   // std::cout / std::endl

using namespace std;  // 练习阶段图省事，正式项目不建议在头文件里 using 整个命名空间
// 注: std::string 规范上应显式 #include <string>，这里靠 <iostream> 间接带进来了

// 1. 定义菜品结构体
class Dish {
    public:
    std::string name;   // 菜名
    double price;       // 单价
 
    // 构造函数方便初始化
    // 两个参数都给了默认值，所以 Dish() 也能构造出"空菜品"，
    // new Dish[n] 批量申请时正是靠这个默认构造函数填满每个槽位
    Dish(const std::string& n = "", double p = 0.0) : name(n), price(p) {}

    // 打印菜品信息
    // 末尾 const 表示不修改成员，const 对象 / const 引用才能调用它
    void printDetail() const {
        std::cout << name << " - ¥" << price << std::endl;
    }
};
 
// 2. 简单的动态数组管理器
class DishMenu {
private:
    // 手写动态数组的三要素：指向堆内存的指针、总容量、已用个数
    // [0, count) 是有效菜品，[count, capacity) 是默认构造出来的空槽
    Dish dishes [100];      // 指向动态数组的指针
    int capacity;      // 当前数组容量
    int count;         // 当前实际菜品数量
 
public:
    // 构造函数
    // 注意: 这里漏了 dishes(nullptr)。成员按声明顺序初始化，dishes 排在第一，
    // 没初始化就是野指针，随后 resize(2) 里的 delete[] dishes 会对它动手（未定义行为）
    DishMenu() : capacity(0), count(0) {

    }
 
    // 析构函数：确保对象销毁时释放内存
    // 注意: 现在只有 dishes = nullptr，少了 delete[] dishes，new 出来的数组没有归还，会内存泄漏
    ~DishMenu() {
    }
 
    // 3. 实现添加菜品功能
    void addDish(const std::string& name, double price) {
        // 如果数组已满，扩容（例如加倍）
        
        // 在末尾添加新菜品  
        // count 既是"现有数量"，也正好是下一个空位的下标
        dishes[count] = Dish(name, price);
        count++;
        
        std::cout << "已添加菜品: " << name << " (价格: " << price << ")" << std::endl;
    }
 
    // 4. 实现删除菜品功能 (根据名称删除第一个匹配项)
    bool removeDish(const std::string& name) {
        int index = -1;   // -1 表示没找到
        // 查找菜品
        for (int i = 0; i < count; ++i) {
            if (dishes[i].name == name) {
                index = i;
                break;
            }
        }
 
        if (index == -1) {
            std::cout << "未找到菜品: " << name << std::endl;
            return false;
        }
 
        // 移动后续元素填补空缺
        // 逐个前移覆盖被删元素，最后 count-- 把有效区间缩短一格（末尾那格留着不用）
        for (int i = index; i < count - 1; ++i) {
            dishes[i] = dishes[i + 1];
        }
        count--;
 
        // 可选：如果利用率太低，可以缩容以节省内存
        // if (capacity > 2 && count <= capacity / 4) {
        //     resize(capacity / 2);
        // }
        
        std::cout << "已删除菜品: " << name << std::endl;
        return true;
    }
 
    // 显示所有菜品
    void displayMenu() {
        std::cout << "--- 当前菜单 ---" << std::endl;
        if (count == 0) {
            std::cout << "(空)" << std::endl;
            return;
        }
        // dishes 只是指向堆内存的裸指针，长度信息在编译器眼里丢失了，
        // 无法推导 begin/end，所以不能用范围 for；按有效元素个数 count 索引遍历
        // 循环上界用 count 而不是 capacity：后面那些空槽没有真实菜品
        for (auto dish : dishes) {
            dish.printDetail();
        }
        std::cout << "----------------" << std::endl;
    }
    
    int getCount() const { return count; }
};
int main(){
    // 用 new 在堆上创建菜单对象，必须和 delete 配对，否则对象本身也泄漏
    DishMenu* my_menu = new DishMenu();
    my_menu->addDish("Fish", 100);     // 第 1 道菜，初始容量 2 够用
    my_menu->addDish("Mutton", 50);    // 第 2 道菜，正好填满容量
    my_menu->displayMenu();            // 遍历打印全部菜品
    delete my_menu;                    // 释放对象，同时触发析构函数
    return 0;
}