#include <iostream>

class Student{
    std::string name;
    public:
    // 可以通过隐式转换创建对象
    Student(std::string name): name(name) {}

};

class Student1{
    int age;
    public:
    // 加上explicit就无法通过隐式转换创建对象，尤其在成员数据只有一个类型的时候会发生
    explicit Student1(int age): age(age) {}
};

int main(){
    Student stu = std::string("xiao");
    Student1 stu2(18);
    Student1* stu3 = new Student1(20);
}