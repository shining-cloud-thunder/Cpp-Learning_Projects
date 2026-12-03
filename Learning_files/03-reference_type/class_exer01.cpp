#include <iostream>
#include <stdlib.h>

void num2(int* b){
    printf("b = %p\n", &b);
}

int* get_value2(int* b){
    return b;
}

void num(int& b){
    printf("b = %p\n", &b);
}

int& get_value(int& value){
    printf("value = %p\n", &value);
    return value;
}

int main(){
    #if 1
    int a = 10;
    printf("a = %p\n", &a);
    num2(&a);
    #endif // 0
    
    #if 0
    int a = 10;
    printf("a = %p\n", &a);
    printf("get_value2(&a) = %p\n", get_value2(&a));
    #endif // 0
    

    #if 0
    int a = 10;
    int &b = a;
    printf("a = %p\n", &a);
    printf("b = %p\n", &b);
    #endif // 0

    #if 0
    int a = 10;
    printf("a = %p\n", &a);
    num(a);
    #endif // 0

    #if 0
    int a = 10;
    printf("a = %p\n", &a);
    printf("get_value(a) = %p\n", &get_value(a));
    #endif // 0
    return 0;
}