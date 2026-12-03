#include <iostream>


void edit_value(int& value){ // 基本类型的引用传递
    value = 100;
}

int &get_value(int& value){ // 引用返回 + 引用传参
    return value;
}

int main(){
    int a = 10;
    edit_value(a); // 不用传递地址
    std::cout << a << std::endl;

    int arr[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    get_value(arr[0]) = 1000;
    std::cout << arr[0] << std::endl;


    return 0;
}