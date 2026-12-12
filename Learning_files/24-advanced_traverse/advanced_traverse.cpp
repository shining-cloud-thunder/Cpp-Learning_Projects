/*

范围循环: 不知道循环次数，只知道范围
无法使用的情况：
1. 想知道元素下标的情况
2. 想知道元素的地址的情况

*/

#include <iostream>
#include <vector>

void test_print_v(std::vector<int> v){
    for(unsigned int i = 0; i < v.size(); i++){
        std::cout << v[i] << " ";
    }
    std::cout << std::endl;
}

void test_print_arr(int arr[5]){
    for(unsigned int i = 0; i < 5; i++){
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}


int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    // auto i 是元素的副本，i += 10 只改动副本，arr 本身不变
    std::cout << "原数组: ";
    test_print_arr(arr);
    
    for (auto i : arr) {
        i += 10;
    }
    std::cout << "不引用遍历后数组: ";
    test_print_arr(arr);
    
    // auto& i 绑定到原元素，这里才是真正修改 arr 里的值
    
    for (auto& i : arr) {
        i += 10;
    }
    std::cout << "引用遍历后数组: ";
    test_print_arr(arr);
    std::cout << std::endl;

    return 0;
}

