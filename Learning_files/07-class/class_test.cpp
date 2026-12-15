#include <iostream>
#include <string>

class animal{
    public:
        inline static std::string name = "animal";
        const int age;
        
    explicit animal(int age): age(age) {}

    void eat(){
        std::cout << name << " is eating" << std::endl;
    }
    void sleep(){
        std::cout << name << " is sleeping" << std::endl;
    }

    void changeName(std::string n){
        name = n;
    }
};


int main(){
    animal a(1);
    animal a1(2);
    std::cout << a.name << std::endl;
    
    a.changeName("cat");
    
    std::cout << a1.name << std::endl;

    return 0;
}