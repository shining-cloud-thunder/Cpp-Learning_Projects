// 练习:
// ·定义基类:Payment(支付)和Order(订单)
// ·定义派生类OnlineOrder，同时继承自Payment 和Order
// ·实现基本的支付和订单功能
// ·观察多继承中成员的访问方式

#include <iostream>
#include <vector>
#include <string>
// using namespace std;

// ·定义基类:Payment(支付)和Order(订单)
class Payment{
    protected:
    double price;

    public:
    Payment(double p): price(p) {}
    Payment(): price(0) {}

    Payment& setPrice(double p) {
        price = p;
        return *this;
    }


};

class Order{
    protected:
    std::string order_id;
    std::string order_status;
    std::vector<std::string> items;

    public:
    Order(std::string o, std::string s, std::vector<std::string> f): order_id(o), order_status(s), items(f) {}
    Order(): order_id("none"), order_status("none"), items() {}

    Order& addItem(std::string item) {
        items.push_back(item);
        return *this;
    }

    Order& updateStatus(std::string s) {
        order_status = s;
        return *this;
    }

};

// 实现基本的支付和订单功能
// 观察多继承中成员的访问方式
class OnlineOrder: public Payment, public Order{
    std::string platform;

    public:
    OnlineOrder(std::string p, std::string o, std::string s, std::vector<std::string> f): platform(p), Order(o, s, f) {}

    bool completeTransaction() {
        return true;
    }

    OnlineOrder& addItem(const std::string& item) {
        Order::addItem(item);       // 复用基类逻辑，必须写 Order:: 限定，否则无限递归
        return *this;
    }
    OnlineOrder& updateStatus(const std::string& s) {
        Order::updateStatus(s);
        return *this;
    }
    OnlineOrder& setPrice(double p) {   // 三个基类方法都要“包一层”
        Payment::setPrice(p);
        return *this;
    }
    double getPrice() const {
        return price;
    }

    void showDetails() const {
        std::cout << "Platform: " << platform << std::endl;
        std::cout << "Order ID: " << order_id << std::endl;
        std::cout << "Order Status: " << order_status << std::endl;
        std::cout << "Items: " << std::endl;
        for (auto i: items) {
            std::cout << i << std::endl;
        }
        std::cout << "Price: " << getPrice() << std::endl;
    }
};

int main(){
    OnlineOrder order1("Web", "1", "pending", {"香蕉", "苹果", "西瓜"});
    order1.addItem("桃子").updateStatus("finished").setPrice(100.0);
    order1.showDetails();
    return 0;
}
