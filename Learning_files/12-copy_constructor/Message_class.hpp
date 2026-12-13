#ifndef MESSAGE_CLASS_HPP
#define MESSAGE_CLASS_HPP
#include <iostream>
#include <cstring>

class Message {
public:
    Message(const char* d, size_t n) : len_(n) {
        data_ = new char[len_];
        memcpy(data_, d, len_);
    };
    // 深拷贝，构造函数重载，拷贝构造重载
    Message(const Message& other){
        len_ = other.len_;
        data_ = new char[len_];
        memcpy(data_, other.data_, len_);
    };
    // 深拷贝，自定义运算符重载，拷贝赋值重载
    Message& operator=(const Message& o){
        // memcpy(a, a)会报错，因为同一个内存地址不可以直接拷贝
        if (this == &o) {
            return *this;
        }

        this->len_ = o.len_;
        // 不可以把大的堆内存直接往小的堆内存上面覆盖
        // memcpy(this->data_, o.data_, o.len_);
        delete[] this->data_;
        this->data_ = new char[len_];
        memcpy(this->data_, o.data_, o.len_);
        return *this;
    }

    ~Message(){
        delete[] data_;
    };                              

    const char* data() const{
        return data_;
    };
    size_t size() const{
        return len_;
    };

private:
    size_t len_  = 0; 
    char*  data_ = nullptr;
};

class Message1 {
public:
    Message1() = default;
    const char* data() const{
        return data_.c_str();
    };

    const char* editData(const char* d){
        data_ = d;
        return data_.c_str();
    };

private:
    inline static std::string data_ = "hello";
};
#endif
