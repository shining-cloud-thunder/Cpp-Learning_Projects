#include <iostream>

// 尽量把右边的参数赋值好
int add1(int a, int b){
    return a + b;
}
// 尽量把右边的值赋好
int add2(int a, int b = 0){
    return a + b;
}
int add3(int a = 0, int b = 0){
    return a + b;
}

int main(){
    // 从左向右赋值，缺省的默认先赋值
    std::cout << add1(1, 2) << std::endl;
    std::cout << add2(2) << std::endl;
    std::cout << add3() << std::endl;
    return 0;
}

