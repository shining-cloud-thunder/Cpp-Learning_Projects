#include <memory>
#include <iostream>
#include <string>
#include <utility>

// 前向声明：animal 里要保存指向 Person 的指针，此时 Person 还没定义
class Person;

// ---------- 1. 反向边用 shared_ptr：形成环，双方都不析构 ----------
class animal{
    public:
        std::shared_ptr<Person> owner;   // 猫的主人，反向强引用 → 成环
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

class Person{
    public:
        std::shared_ptr<animal> pet;
        // 形参改名并 move 进成员，避免与成员同名，也少一次计数加减
        explicit Person(std::shared_ptr<animal> p_pet) : pet(std::move(p_pet)) {}
        ~Person() { std::cout << "Person is deconstructed!" << std::endl; }
};

void cycleLeak() {
    std::cout << "--- 强引用成环（会泄漏）---" << std::endl;
    std::shared_ptr<Person> p1 = std::make_shared<Person>(std::make_shared<cat>(1));
    p1->pet->owner = p1;   // Person1 → Cat1 → Person1，环出现

    std::cout << "Person 计数 = " << p1.use_count() << std::endl;    // 2
    std::cout << "Cat 计数 = " << p1->pet.use_count() << std::endl;  // 1
}   // p1 释放后 Person 计数只降到 1（Cat1::owner 还持有），两个对象都不析构

void normalCase() {
    std::cout << "--- 单向引用（正常析构）---" << std::endl;
    std::shared_ptr<Person> p2 = std::make_shared<Person>(std::make_shared<cat>(2));
}   // 正常：Person → cat → animal 依次析构

// ---------- 2. 反向边换成 weak_ptr：环被断开 ----------
class PersonW;
class animalW{
    public:
        std::weak_ptr<PersonW> owner;   // 只观察，不增加强计数
        const int age;
        virtual ~animalW() { std::cout << "animalW is deconstructed!" << std::endl; }
    explicit animalW(int age): age(age) {}
};

class catW : public animalW{
    public:
        explicit catW(int age): animalW(age) {}
        ~catW() { std::cout << "catW is deconstructed!" << std::endl; }
};

class PersonW{
    public:
        std::shared_ptr<animalW> pet;
        explicit PersonW(std::shared_ptr<animalW> p_pet) : pet(std::move(p_pet)) {}
        ~PersonW() { std::cout << "PersonW is deconstructed!" << std::endl; }
};

void weakFix() {
    std::cout << "--- 反向边用 weak_ptr（正常析构）---" << std::endl;
    std::shared_ptr<PersonW> p3 = std::make_shared<PersonW>(std::make_shared<catW>(3));
    p3->pet->owner = p3;   // 只增加弱计数，强计数仍是 1

    std::cout << "PersonW 计数 = " << p3.use_count() << std::endl;   // 1
    // weak_ptr 不能直接 ->，必须先 lock() 提升并判空
    if (std::shared_ptr<PersonW> owner = p3->pet->owner.lock()) {
        std::cout << "lock() 成功：主人还活着" << std::endl;
    }
}   // p3 释放 → 强计数归零 → PersonW、catW、animalW 全部正常析构

int main(){
    normalCase();   // 先看无环的正常情况
    cycleLeak();    // 再看强引用成环：不析构，泄漏
    weakFix();      // 最后看 weak_ptr 断开环：正常析构
    return 0;
}
