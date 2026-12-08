#include <iostream>
#include <mutex>

class Data
{
    Data() : data(100) {}        // 私有构造函数
    Data(const Data &) = delete; // 禁止拷贝
public:
    ~Data() {}
    static Data *getInstance()
    {
        // 在第一次调用时才创建实例
        if (instance == nullptr) // 判断静态指针
        {
            static std::mutex mtx;
            std::cout << "111" << std::endl;
            std::lock_guard<std::mutex> lock(mtx);
            // 给申请空间
            instance = new Data();
        }

        return instance;
    }
    void showData()
    {
        std::cout << data << std::endl;
    }

private:
    int data;
    static Data *instance; // 静态指针
};

// 初始化静态指针为 空指针
Data *Data::instance = nullptr;

void print()
{
    // 创建对象（类的具体实例化）
    // Data instance;
    // 在类加载时就创建实例（用 static 修饰 类）
    Data *mydata = Data::getInstance(); // 获取静态实例
    mydata->showData();
}

int main(void)
{
    Data *mydata = Data::getInstance(); // 获取静态实例
    mydata->showData();

    print();

    return 0;
}