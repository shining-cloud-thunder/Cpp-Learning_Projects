#include <iostream>

class Data
{

    Data() : data(100) {}        // 私有构造函数
    Data(const Data &) = delete; // 禁止拷贝
public:
    ~Data() {}
    static Data &getInstance()
    {
        return instance;
    }
    void showData()
    {
        std::cout << data << std::endl;
    }

private:
    int data;
    static Data instance; // 静态实例
};

// 类加载时初始化
Data Data::instance;

// 调用形式一：函数体使用单例模式
void print()
{
    // 创建对象（类的具体实例化）
    // Data instance;
    // 在类加载时就创建实例（用 static 修饰 类）
    Data &mydata = Data::getInstance(); // 获取静态实例
    mydata.showData();
}

// 主函数中
int main(void)
{
    Data &mydata = Data::getInstance(); // 获取静态实例
    mydata.showData();
    print();

    return 0;
}