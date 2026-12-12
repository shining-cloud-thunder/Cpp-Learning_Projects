#include <vector>
#include <iostream>

// 1. 定义菜品结构体
class Dish {
    public:
    std::string name;   // 菜名 这里不可以用const修饰，因为vector在运行时会修改name，会套上赋值运算符
    double price;       // 单价

    Dish(const std::string& n = "", double p = 0.0) : name(n), price(p) {}

    void printDetail() const {
        std::cout << name << " - ¥" << price << std::endl;
    }
};

class DishMenu {
private:
    std::vector<Dish> dishes;             

public:
    DishMenu() : dishes(0) {
    }
    ~DishMenu() = default;

    void addDish(const std::string& name, double price) {

        dishes.push_back(Dish(name, price));
        
        std::cout << "已添加菜品: " << name << " (价格: " << price << ")" << std::endl;
    }

    bool removeDish(const std::string& name) {
        int index = -1;   
        for (auto it = dishes.begin(); it != dishes.end(); ++it) {
            if (it->name == name) {
                dishes.erase(it);
                break;
            }
        }
        
        if (index == -1) {
            std::cout << "未找到菜品: " << name << std::endl;
            return false;
        }
        
        std::cout << "已删除菜品: " << name << std::endl;
        return true;
    }
 
    // 显示所有菜品
    void displayMenu() {
        std::cout << "--- 当前菜单 ---" << std::endl;
        if (dishes.size() == 0) {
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
    
    int getCount() const { return dishes.size(); }
};


int main(){
    DishMenu menu;
    menu.addDish("鱼香肉丝", 10.0);
    menu.addDish("红烧肉", 12.0);
    menu.addDish("青椒肉丝", 11.0);
    menu.displayMenu();
    menu.removeDish("红烧肉");
    menu.displayMenu();
    return 0;
}