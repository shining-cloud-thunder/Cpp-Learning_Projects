#include <iostream>
#include <string>

int main(){
// 1.字符串的拼接
#if 0
    std::string str1 = "hello world!";
    std::string str2 = "nihao";

    std::string str3 = str1 + str2;
    std::cout << str3.length() << std::endl;
    std::cout << sizeof(str3) << std::endl;
    std::cout << str3 << std::endl;
#endif
// 2.字符串的比较
#if 0
    std::string str1 = "hello world!";
    std::string str2 = "hello world!";

    std::cout << str1.compare(str2) << std::endl;

#endif
// 3.字符串的复制
#if 0
    std::string str1 = "hello world!";
    std::string str2 = "nihao";

    str2 = str1;
    std::cout << str2 << std::endl;
#endif
// 4.字符串的长度
#if 0
    std::string str1 = "hello world!";

    std::cout << str1.length() << std::endl;
#endif
// 5.字符串的大小
#if 0
    std::string str1 = "hello world!";
    std::cout << str1.size() << std::endl;
#endif

#if 0
    // 字符串的 data() 方法：返回字符串的指针，指向字符串的第一个字符

    std::string data = "nihao123";
    std::cout << data.data() << std::endl;

#endif

#if 1
    std::string str1 = "hello = 123";
    std::string str2 = "123";
    // find 方法：查找子字符串的第一个字符的索引
    std::cout << str1.find("=") << std::endl;
    // substr 方法：返回子字符串
    // 1.substr(起始索引, 子字符串的长度)
    // 2.substr(起始索引)：从起始索引开始到字符串结束的子字符串
    std::cout << str1.substr(str1.find("=") + 1) << std::endl;

    // find_first_not_of 方法：查找第一个不在子字符串中的字符的索引
    std::cout << str2.find_first_not_of("2") << std::endl;

#endif

    return 0;
}