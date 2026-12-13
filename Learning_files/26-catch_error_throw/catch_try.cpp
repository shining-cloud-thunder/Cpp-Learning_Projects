#include <exception>
#include <fstream>
#include <iostream>
#include <string>

class FileException : public std::exception {
public:
    enum class Code {
        OPEN_FILE_FAILED,
        WRITE_FILE_FAILED,
        CLOSE_FILE_FAILED,
        PERMISSION_FAILED,
    };

    // 懒汉单例：第一次调用时才真正 new 出对象
    static FileException* getInstance() {
        if (instance == nullptr) {
            instance = new FileException();  // 只有这里能 new，因为构造函数是私有
        }
        return instance;
    }
    
    FileException& setError(Code code) {
        code_ = code;
        return *this;
    }
    
    const char* what() const noexcept override {
        switch (code_) {
            case Code::OPEN_FILE_FAILED:  return "open file failed";
            case Code::WRITE_FILE_FAILED: return "write file failed";
            case Code::CLOSE_FILE_FAILED: return "close file failed";
            case Code::PERMISSION_FAILED: return "permission denied";
        }
        return "unknown file error";
    }
    
    private:
    FileException() = default;
    static FileException* instance;
    
    Code code_ = Code::OPEN_FILE_FAILED;
};

// 类内只是声明，必须在这里给出定义，否则链接时报 undefined reference
// instance 是私有成员也没关系：static 数据成员的类外定义不受访问控制限制
FileException* FileException::instance = nullptr;

void writeFile(const std::string& path, const std::string& text) {
    std::ofstream ofs(path);
    // 打开失败（目录不存在、权限不足等）
    if (!ofs.is_open()) {
        throw FileException::getInstance()->setError(FileException::Code::OPEN_FILE_FAILED);
    }

    ofs << text;
    if (!ofs) {
        throw FileException::getInstance()->setError(FileException::Code::WRITE_FILE_FAILED);
    }

    ofs.close();
    if (ofs.fail()) {
        throw FileException::getInstance()->setError(FileException::Code::CLOSE_FILE_FAILED);
    }

}

int main() {
    // 1. 目录不存在，必然打开失败，用来演示异常被捕获
    try {
        writeFile("nosuch_dir/test.txt", "hello world");
        std::cout << "write ok" << std::endl;
    }
    // 用基类引用捕获，靠虚函数多态调到你重写的 what()
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    // 2. 正常路径，写入成功
    try {
        writeFile("test.txt", "hello world");
        std::cout << "write ok" << std::endl;
    }
    // 派生类要写在基类前面，否则永远进不来
    catch (const FileException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << std::endl;
    }

    return 0;
}
