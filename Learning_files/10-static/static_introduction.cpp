#include <iostream>

class A{
public:
    inline static int a = 100;
    const int b;

    A(int b = 0) : b(b) {}
};

int &num(){
    static int b = 1000;
    return b;
}

int main(){
    std::cout << A::a << std::endl;
    std::cout << num() << std::endl;
    return 0;
}