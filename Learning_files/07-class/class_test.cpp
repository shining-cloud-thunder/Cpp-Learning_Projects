#include <iostream>
#include <string>

class animal{
    public:
        std::string name;
        int age;
        
    void eat(){
        std::cout << name << " is eating" << std::endl;
    }
    void sleep(){
        std::cout << name << " is sleeping" << std::endl;
    }
};


int main(){
    return 0;
}