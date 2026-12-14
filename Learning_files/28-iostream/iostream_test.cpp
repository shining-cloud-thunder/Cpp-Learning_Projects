#include <fstream>
#include <ios>
#include <iostream>

extern "C" {}
/*
文件操作
1. 引入头文件，创建流对象

*/

int main() {
    // 1.创建文件流对象
    std::fstream file1;
    // 只创建流对象，不绑定任何文件，文件名和 mode 留到 open 时再指定
    std::fstream file2;
    
// 2.打开文件 文本模式打开
#if 1
    /*
    open(const char *s, ios_base::openmode mode = ios_base::in | ios_base::out)
    */
    file1.open("src.txt", std::ios_base::in | std::ios_base::out);
    // 用 in | out 打开，文件必须已存在，否则打开失败进入 failbit
    file2.open("tar.txt", std::ios_base::in | std::ios_base::out);

    // 2.1 检查文件是否打开成功
    if(!file1.is_open()){
        std::cerr << "Error: File not found" << std::endl;
        return 1;
    }
    if(!file2.is_open()){
        std::cerr << "Error: File not found" << std::endl;
        return 1;
    }
    
    // 3.读写文件， 文本模式和二进制模式
    // 文本模式
    std::string str;

    // 读取一行内容用getline函数
    std::getline(file1, str);
    std::cout << str << std::endl;
    // while (std::getline(file1, str)) {
    //     std::cout << str << std::endl;
    // }

    // // 用文件流模式读取并输出全部内容
    // file1 >> str;
    // std::cout << str << std::endl;
    // // 写入文件
    // file2 << str << std::endl;

#endif

// 二进制模式打开文件
#if 0
    file1.open("src_binary", std::ios_base::in | std::ios_base::out | std::ios_base::binary);
    // truncate: 截断文件，如果文件已存在，截断到0字节
    file2.open("tar_binary", std::ios_base::in | std::ios_base::out | std::ios_base::binary | std::ios_base::trunc);

    file1.seekg(0, std::ios::end);             // 读指针移到文件尾
    const std::streamoff size = file1.tellg(); // 当前位置 = 文件字节数，失败返回 -1
    file1.seekg(0, std::ios::beg);             // 回到开头，否则读到的是空

    // 读取二进制内容
    std::string buf;
    buf.resize(size);
    file1.read(buf.data(), buf.size());
    std::cout << "Binary content: " << std::hex << buf << std::endl;
    // 写入文件
    file2.write(buf.data(), size);

#endif

    // 4.关闭文件
    file1.close();
    file2.close();
    return 0;
}