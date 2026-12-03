# namespace
1. 作用：namespace 在 C++ 里的核心意义是给名字划地盘，防止名字冲突。可以替代 C 中靠库名前缀（常含下划线）来避免冲突的做法。
2. “命名空间声明一般写在头文件；.cpp 中重新打开同名命名空间放定义；匿名命名空间一般写在 .cpp 中”。
3. std:: 是限定名，任何文件任何作用域只要包含了对应头文件就能直接写，不需要也不依赖任何 using；有作用域限制的只是 using namespace std; 和 using std::cout; 这种简写声明一般只有在main函数体内写。

# cin&cout_feature
1. 输入输出的机制特性
```cpp
#include <iostream>

int main(void){
    std::cout << "hello world!";
    while(1){
        
    }
    return 0;
}
```
没有遇到换行符号就不会输出，直到遇到换行符号才会输出。

2. 输入输出没有占位符
3. 链式调用可以拼接不同基本类型的变量