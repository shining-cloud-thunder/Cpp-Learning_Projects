#include <iostream>
#include <cstring>

namespace student{
    int id;
    std::string name;
    int age;
}

namespace school{
    namespace student{
        std::string name;
        int age;
        int id;
        double score;
    }
    namespace teacher{
        int id;
        double salary;
        int age;
    }
}

// 匿名命名空间，只能在当前文件中使用，作用域限制
namespace {
    std::string msg;
    int code;
}

int main(){
#if 0
    // 显示访问命名空间中的变量
    school::student::name = "张三";
#endif
#if 0
    // 隐式命名空间中的变量
    msg = "hello world";
#endif



return 0;
}