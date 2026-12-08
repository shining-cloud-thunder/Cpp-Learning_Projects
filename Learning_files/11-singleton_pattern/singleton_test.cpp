#include <iostream>
// extern "C"{
//     #include <stdio.h>
// }
using namespace std;
class A{
    private:
    static A * m_instance;
    string m_name;

    A(){}
    A(const A &) = delete;
    ~A(){}

    public:
    static A * newInstance(){
        if (m_instance == nullptr)
        {
            m_instance = new A();
        }
        return m_instance;
    }

    void setName(string name){
        m_name = name;
    }

    void showName(){
        cout << m_name << endl;
    }
};
// 初始化静态成员
A *A::m_instance = nullptr;

int main(){
    A *my_instance = A::newInstance();
    // A *my_instance2 = A::newInstance();
    cout << my_instance << endl;
    // cout << my_instance2 << endl;

}