// 练习:
// 创建菜品动态数组，赋值相关菜品，并使用auto+for遍历打印。
#include <iostream>

using namespace std;

class Dish
{
    string m_name;
    int m_price;
    public:
    Dish(string name, int price): m_name(name), m_price(price){
    }

    void showDetail(){
        cout << this->m_name << " " << this->m_price << endl;
    }

    bool editPrice(int newPrice){
        this->m_price = newPrice;
        return true;
    }

};

int main(){
    Dish d1("Fish", 100);
    Dish d2("Mutton", 50);
    Dish* menu [] = {
        &d1,
        &d2,
        new Dish("apple", 20)
    };

    for (auto it : menu){
        it->showDetail();
    }
}