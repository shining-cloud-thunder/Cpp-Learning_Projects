#include <iostream>

class DynamicArr{
    public:
        int m_capacity;
        int m_init_val;
        int * arr;
    
        DynamicArr(int capacity, int init_val): m_capacity(capacity), m_init_val(init_val){
            arr = new int [capacity];
            for(int i = 0; i < capacity; i++){
                arr[i] = init_val + i;
            }
        }

        int editDynamicArr(int position, int edited_val){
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

        int sumDynamicArr(){
            int ret = 0;
            for(int i = 0; i < m_capacity; i++){
                ret += arr[i];
            }
            return ret;
        }

        int deleteDynamicArrEle(int position){
            if(position < m_capacity){
                for(int i = position; i < m_capacity - 1; i++){
                    arr[i] = arr[i + 1];
                }
                m_capacity--;
                return 0;
            }else{
                std::cout << "position out of range" << std::endl;
                return -1;
            }
        }

        
        ~DynamicArr(){
            delete[] arr;
        }

        int enlargeDynamicArr(){
            int new_capacity = m_capacity * 2;
            enlargeDynamicArr(new_capacity);
            return 0;
        }

        int enlargeDynamicArr(int new_capacity){
            if(new_capacity > m_capacity){
                int * new_arr = new int [new_capacity];
                for(int i = 0; i < m_capacity; i++){
                    new_arr[i] = arr[i];
                }
                delete[] arr;
                arr = new_arr;
                m_capacity = new_capacity;
                return 0;
            }else{
                std::cout << "new_capacity must be greater than m_capacity" << std::endl;
                return -1;
            }
        }

};


int main(void){
    #if 0
    // new delete

    // 堆内存分配 
    int * p1 = new int(1);
    std::cout << *p1 << std::endl;
    *p1 = 100;
    std::cout << *p1 << std::endl;
    delete p1;

    // 数组内存分配
    int * arr = new int[10];
    for(int i = 0; i < 10; i++){
        arr[i] = i;
    }

    // 数组内存释放
    delete[] arr;
    #endif

    #if 1
    DynamicArr my_arr(10, 0);
    // my_arr.printDynamicArr();
    my_arr.editDynamicArr(1, 88);
    // my_arr.printDynamicArr();
    
    DynamicArr my_arr2(10, 100);
    // my_arr2.printDynamicArr();
    // std::cout << my_arr2.sumDynamicArr() << std::endl;
    my_arr2.enlargeDynamicArr(300);
    my_arr2.printDynamicArr();



    #endif

    return 0;
}