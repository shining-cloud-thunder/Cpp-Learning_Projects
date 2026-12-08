#include <iostream>
using namespace std;


class Student{
    string name;
    int *age;
    
    public:
    Student(){}
    Student(string name, int age): name(name), age(new int(age)){}
    Student(const Student &another_stu){   // s3(s1);
        std::cout << "copy constructor" << std::endl;
        age = new int(*another_stu.age); // 括号里面的是申请的东西，但是大小是自动计算的，用户不需要关心
    }

    // Student(const Student& other): name(other.name), age(other.age){}
    string getName(){return name;}
    int getAge(){return *age;}

    ~Student(){
        delete age;
    }
};

class Student1{
    string name;
    int *age;
    public:
    Student1(){}
    Student1(string name, int age): name(name), age(new int(age)){}
    // Student1(const Student1& other): name(other.name), age(other.age){}
    string getName(){return name;}
    int getAge(){return *age;}
    ~Student1(){
        delete age;
    }
};


int main(){
    // 浅拷贝
    Student s1("张三", 18);
    Student s2 = s1;

    Student s3(s1);


    return 0;
}