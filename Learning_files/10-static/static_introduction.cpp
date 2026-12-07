#include <iostream>

class A{
public:
    static int a;
};


int A::a = 100;

int &num(){
    static int b = 1000;
    return b;
}


int main(){
    std::cout << A::a << std::endl;
    std::cout << num() << std::endl;
    return 0;
}