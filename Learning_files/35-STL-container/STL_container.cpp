#include <iostream>
#include <string>
#include <map>
#include <unordered_map>
#include <vector>
#include <list>
#include <set>
#include <unordered_set>
#include <queue>
#include <stack>
#include <algorithm>
#include <numeric>
#include <memory>
#include <tuple>
#include <variant>
#include <any>
#include <functional>

/*
1.使用 queue 实现订单队列：支持新订单入队、取出最旧订单处理、查看待处理订单数量。
2.使用 stack 实现操作撤销：记录购物车的添加操作，支持撤销上一步添加的菜品。
*/

class Cuisine {
public:
    std::string name;
    int price;
    Cuisine() = default;
    Cuisine(const std::string& name, int price) : name(name), price(price) {}
    ~Cuisine() = default;
};

class Order{
    std::vector<Cuisine> order_list;
};


int main(){
    std::map<int, Cuisine> menu;
    menu[1] = {"鱼香肉丝", 10};
    menu[2] = {"红烧肉", 15};
    menu[3] = {"青椒肉丝", 12};
    menu[4] = {"皮蛋瘦肉", 12};
    menu[5] = {"麻辣烫", 15};
    menu[6] = {"酸菜鱼", 30};
    
    std::vector<Cuisine> order;
    order.push_back(menu[1]);
    order.push_back(menu[2]);
    order.push_back(menu[3]);

    std::queue<Order> order_queue;

}
