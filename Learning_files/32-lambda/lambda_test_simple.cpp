#include <iostream>

int main(){
    auto add = [](int x, int y) { return x + y; };

    double num1 = 3.14;
    double num2 = 2.71;
    auto add_double = [&](int x, int y) { return x + num1++ + num2 + y; };
    std::cout << "x = " << num1 << std::endl;
    double ret = add_double(1, 2);
    std::cout << "add_double(1, 2) = " << ret << std::endl;
    std::cout << "x = " << num1 << std::endl;
    
}
