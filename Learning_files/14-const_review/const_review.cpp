#include <iostream>

using namespace std;

class Dish
{
    const string m_name;
    const int m_price;
    public:
    Dish(string name, int price): m_name(name), m_price(price){
    }

    string printName() const {
        return this->m_name;
    }

    int printPrice() const {
        return this->m_price;
    }

    const Dish& comparePrice(const Dish& other) const {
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

}