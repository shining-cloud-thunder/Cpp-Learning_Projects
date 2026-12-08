#include <iostream>

using namespace std;
class Dish
{
    string m_name;
    int m_price;
    public:
    Dish(string name, int price){
        this->m_name = name;
        this->m_price = price;
    }
    Dish& setName(string m_name){
        this->m_name = m_name;
        return *this;
    }
    Dish& setPrice(int m_price){
        this->m_price = m_price;
        return *this;
    }

    string printName() const {
        return this->m_name;
    }

    int printPrice() const {
        return this->m_price;
    }

    Dish& comparePrice(Dish& other){
        if(this->m_price > other.m_price){
            cout << this->m_name << " is more expensive than " << other.m_name << endl;
            return *this;
        }
        else{
            cout << this->m_name << " is less expensive than " << other.m_name << endl;
            return other;
        }
    }
};

int main(){
    Dish d1("Fish", 100);
    Dish d2("Mutton", 50);
    Dish expensive_dish = d1.comparePrice(d2);
    cout << "The expensive dish is " << expensive_dish.printName() << endl;
    d2.setPrice(200).setName("Beef");
    Dish expensive_dish2 = d1.comparePrice(d2);
    cout << "The price of " << expensive_dish2.printName() << " is " << expensive_dish2.printPrice() << endl;


    return 0;
}