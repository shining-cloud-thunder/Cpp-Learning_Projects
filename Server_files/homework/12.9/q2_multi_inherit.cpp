// 题目二：多继承和调用次序
#include <iostream>
#include <string>
#include <cstdint>

// 这题要观察构造/析构顺序，所以 Server 的构造和析构也打印
class Server {
private:
    std::string m_name;
    uint16_t m_port;

public:
    Server(const std::string &name, uint16_t port) : m_name(name), m_port(port) {
        std::cout << "构造 Server" << std::endl;
    }

    ~Server() {
        std::cout << "析构 Server" << std::endl;
    }

    virtual void start() const {
        std::cout << "启动 " << m_name << "，监听 " << m_port << std::endl;
    }

    virtual std::string handle(const std::string &url) const {
        (void)url;
        return "基类无法处理请求";
    }
};

class ILogger {
protected:
    int m_level;

public:
    ILogger(int level) : m_level(level) {
        std::cout << "构造 ILogger" << std::endl;
    }

    ~ILogger() {
        std::cout << "析构 ILogger" << std::endl;
    }

    virtual void log(const std::string &msg) const {
        std::cout << "[LOG][级别 " << m_level << "] " << msg << std::endl;
    }

    int get_level() const { return m_level; }
};

class ICodec {
protected:
    int m_level; // 故意和 ILogger 同名

public:
    ICodec(int level) : m_level(level) {
        std::cout << "构造 ICodec" << std::endl;
    }

    ~ICodec() {
        std::cout << "析构 ICodec" << std::endl;
    }

    virtual std::string encode(const std::string &raw) const {
        return "ENC(" + raw + ")";
    }

    int get_level() const { return m_level; }
};

class FileServer : public Server, public ILogger, public ICodec {
private:
    std::string m_log_path;

public:
    FileServer(const std::string &name, uint16_t port, int logLevel, int codecLevel,
               const std::string &logPath)
        : Server(name, port), ILogger(logLevel), ICodec(codecLevel), m_log_path(logPath) {
        // m_level = 3;        // 编译报错：ILogger 和 ICodec 都有 m_level，编译器不知道是哪一个
        ILogger::m_level = 3;  // 必须用类名限定
        // get_level();         // 同样有歧义，必须写成 ILogger::get_level()
        std::cout << "构造 FileServer" << std::endl;
    }

    ~FileServer() {
        std::cout << "析构 FileServer" << std::endl;
    }

    void serve(const std::string &url) const {
        // 预期输出里带 GET 前缀，所以这里拼一个完整的请求行再交给 log / encode
        std::string request = "GET " + url;
        log(request);
        std::cout << encode(request) << std::endl;
        // 预期输出的第三行是启动信息，所以这里调用 start()
        start();
    }
};

// 一个对象有三种身份
void check_identities(FileServer &fs) {
    Server *s = &fs;
    ILogger *l = &fs;
    ICodec *c = &fs;
    s->start();
    l->log("hi");
    std::cout << c->encode("abc") << std::endl;
}

int main() {
    FileServer fs("FILE-1", 8081, 3, 4, "/var/log/file.log");
    fs.serve("/index.html");

    // check_identities(fs); // 需要验证三种身份时取消注释

    return 0;
}
