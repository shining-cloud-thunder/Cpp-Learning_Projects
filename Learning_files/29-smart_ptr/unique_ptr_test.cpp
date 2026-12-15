#include <memory>
#include <iostream>


class animal{
    public:
        inline static std::string name = "animal";
        const int age;
        virtual ~animal() { std::cout << "animal is deconstructed!" << std::endl; }
    explicit animal(int age): age(age) {}
};

class cat : public animal{
    public:
        explicit cat(int age): animal(age) {}
        ~cat() { std::cout << "cat is deconstructed!" << std::endl; }
};


int main(){
    std::unique_ptr<animal> a(new animal(1));
    a->name = "cat";
    cat* c = new cat(2);
    std::cout << c->name << std::endl;
    delete c;
    std::cout << static_cast<animal*>(c)->name << std::endl;
}
