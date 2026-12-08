#ifndef MESSAGE_CLASS_HPP
#define MESSAGE_CLASS_HPP
#include <iostream>
#include <cstring>

class Message {
public:
    Message(const char* d, size_t n){
        len_ = n;
        data_ = new char[len_];
        memcpy(data_, d, len_);
    };
    Message(const Message& other){
        // len_ = other.len_;
        // data_ = new char[len_];
        // memcpy(data_, other.data_, len_);
    };
    Message& operator=(const Message& o);    // 要你实现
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
#endif
