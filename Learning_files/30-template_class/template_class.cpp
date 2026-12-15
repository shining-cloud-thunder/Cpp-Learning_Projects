#include <iostream>
#include <vector>

// T是通用类型
template <typename T>
class Box{
private:
    T data;  // 用占位符T定义成员变量
public:
    // 成员函数也可以用T做参数、返回值
    void set(T value) {
        data = value;
    }
    
    T get() {
        return data;
    }
};

// 特化的参数列表必须和主模板的参数个数匹配
// 前面还是要写一样的模板声明
template <typename T>
class Box <T*>
{
    
};

template <typename T1, typename T2>
class DynamicArr{
public:
    T1 m_capacity, m_init_val, m_position;
    // 数组内可以是不同的类型
    std::vector<T2> arr;

    DynamicArr(T1 capacity, T2 init_val): m_capacity(capacity), m_init_val(init_val){
        arr.resize(capacity);
        for(int i = 0; i < capacity; i++){
            arr[i] = init_val + i;
        }
    }

    ~DynamicArr(){
        arr.clear();
    }
    
    int editDynamicArr(T1 position, T1 edited_val){
        if(position < m_capacity){
            arr[position] = edited_val;
            return 0;
        }else{
            std::cout << "position out of range" << std::endl;
            return -1;
        }
    }

    void printDynamicArr(){
        for(int i = 0; i < m_capacity; i++){
            std::cout << arr[i] << " ";
        }
    }

};


int main(){
    Box<int> box1;
    box1.set(100);
    std::cout << "box1.get() = " << box1.get() << std::endl;

    DynamicArr<int, int> arr1(5, 100);
    arr1.printDynamicArr();
    arr1.editDynamicArr(2, 200);
    arr1.printDynamicArr();
    return 0;
}