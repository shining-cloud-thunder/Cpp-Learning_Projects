/*
Logger class 单例模式 懒汉
TcpAddress class
TcpListener class
TcpConnection class
*/

#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <exception>
#include <string>
#include <iostream>
#include <chrono>
#include <ctime>
#include <cstdint>
#include <fstream> // Line:90-93

extern "C"{
    #include <string.h>
    #include <sys/socket.h>
    #include <sys/types.h>
    #include <netinet/in.h>
    #include <unistd.h>
    #include <arpa/inet.h>
}

class Logger {
private:
    std::string m_log_level;
    std::string m_log_time;
    std::string m_log_msg;
    // [FIX] 原来只声明不定义，链接时报 undefined reference；头文件里补 inline 定义并给初值
    inline static std::string m_log_file = "log.txt";
    inline static Logger *instance = nullptr;
    
    Logger(){
        this->m_log_file = "log.txt";
    };
    /// @brief copy constructor delete!
    Logger(const Logger &logger) = delete;
    ~Logger(){
        delete instance;
    };

public:

    static Logger *getInstance() {
        if (instance == nullptr) {
            instance = new Logger();
        }
        return instance;
    };

    /// @brief log level, The higher the value, the more severe the condition.
    enum LogLevel { NONE, TRACE, DEBUG, INFO, WARN, ERROR, FATAL };

    /// @brief convert log level to string
    /// @param level log level
    /// @return std::string log level string
    /// @note if log level is unknown, return "UNKNOWN"
    static std::string levelToString(LogLevel level) {
        switch (level) {
        case NONE: return "NONE";
        case TRACE: return "TRACE";
        case DEBUG: return "DEBUG";
        case INFO: return "INFO";
        case WARN: return "WARN";
        case ERROR: return "ERROR";
        case FATAL: return "FATAL";
        default: return "UNKNOWN";
        }
    };

    void setLevel(LogLevel level) { m_log_level = levelToString(level); };

    /// @brief get log timestamp
    /// @return std::string log timestamp string in format of "YYYY-MM-DD HH:MM:SS"
    static std::string getTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tm = *std::localtime(&t);
        char buf[64];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
        return std::string(buf);
    }

    void log (LogLevel level, const std::string&msg){
        m_log_level = levelToString(level);
        m_log_time = getTimestamp();
        m_log_msg = msg;
        // format log message
        std::string log_msg = 
        "[" + m_log_time + "] " + "[" + m_log_level + "] " + m_log_msg;
        // write log message to file
        std::ofstream ofs(m_log_file, std::ios::app);
        ofs << log_msg << std::endl;
        ofs.close();
    }
};

class TcpAddress {
    std::string m_ip;
    uint16_t m_port;

public:
    TcpAddress& set_ip(const std::string &ip) { this->m_ip = ip; return *this; }
    TcpAddress& set_port(uint16_t port) { this->m_port = port; return *this; }

    std::string get_ip() const { return m_ip; }
    uint16_t get_port() const { return m_port; }

    /// @brief print address
    void printAddr() const {
        std::cout << "listen_addr: " << get_ip() << ", Port: " << get_port() << std::endl;
    }

    const std::string toString() const {
        return "IP: " + m_ip + ", Port: " + std::to_string(m_port);
    }

    // 题目三：运算符重载
    bool operator==(const TcpAddress &other) const {
        return m_ip == other.m_ip && m_port == other.m_port;
    }

    bool operator!=(const TcpAddress &other) const {
        return !(*this == other);
    }

    bool operator<(const TcpAddress &other) const {
        if (m_ip != other.m_ip) {
            return m_ip < other.m_ip;
        }
        return m_port < other.m_port;
    }

    friend std::ostream& operator<<(std::ostream &os, const TcpAddress &addr) {
        os << addr.m_ip << ":" << addr.m_port;
        return os;
    }
};

// 一个listener一个客户端套接字
class TcpListener {
private:
    // 本地监听套接字fd
    int m_listen_fd;
    // [FIX] 同上，原来只声明不定义导致 undefined reference
    inline static const int m_backlog = 128;
    TcpAddress m_addr;
    std::string m_err_msg;

    // 一个listener一个客户端套接字
    // [FIX] 同上，原来只声明不定义导致 undefined reference
    inline static int conn_fd = -1;
    TcpAddress conn_addr;

public:
    TcpListener(const int backlog = 128){
        // 先初始化成-1，等start()再创建
        this->m_listen_fd = -1;
        this->m_addr.set_ip("0.0.0.0").set_port(9001);
        this->m_err_msg = "TcpListener init success";
    };
    ~TcpListener(){
        close(m_listen_fd);
    };

    void printErrorMsg() const {
        std::cout << "error msg: " << m_err_msg << std::endl;
    };

    bool start() {
        // init local socket
        int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
        this->m_listen_fd = sock_fd;
        if (sock_fd < 0) {
            this->m_err_msg = "socket_fd create failed";
            this->printErrorMsg();
            return false;  
        }
        // 绑定本地的监听socket
        this->m_listen_fd = sock_fd;
        std::cout << "socket_fd init success" << std::endl;

        // 设置 SO_REUSEPORT 选项（必须在 bind 之前）
        int opt = 1;
        if (setsockopt(m_listen_fd, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
            perror("setsockopt(SO_REUSEPORT) failed");
            close(m_listen_fd);
            return false;
        }

        // bind
        struct sockaddr_in sockaddr;
        sockaddr.sin_family = AF_INET;
        sockaddr.sin_addr.s_addr = inet_addr(m_addr.get_ip().c_str());
        sockaddr.sin_port = htons(m_addr.get_port());
        if (bind(m_listen_fd, (struct sockaddr *)&sockaddr, sizeof(sockaddr)) < 0) {
            this->m_err_msg = "bind failed";
            this->printErrorMsg();
            return false;
        }
        std::cout << "bind success" << std::endl;

        // listen
        if (listen(m_listen_fd, m_backlog) < 0) {
            this->m_err_msg = "listen failed";
            this->printErrorMsg();
            return false;
        }
        std::cout << "listen success" << std::endl;
        return true;
    };

    struct sockaddr_in sockaddr;
    socklen_t sockaddr_size = sizeof(sockaddr);
    // 把客户端fd吐出来
    int acceptOneClient() {
        int conn_fd_temp = accept(m_listen_fd, (struct sockaddr *)&sockaddr, &sockaddr_size);
        if (conn_fd_temp < 0) {
            this->m_err_msg = "accept failed";
            this->printErrorMsg();
            return -1;
        }
        std::cout << "accept success" << std::endl;
        this->conn_fd = conn_fd_temp;
        return this->conn_fd;
    }
    // 获取客户端地址
    TcpAddress getClientAddr() const {
        TcpAddress addr_temp;
        addr_temp.set_ip(inet_ntoa(sockaddr.sin_addr)).set_port(ntohs(sockaddr.sin_port));
        return addr_temp;
    }
};

class TcpConnection {
    // [FIX] 同上，原来只声明不定义导致 undefined reference
    inline static int m_conn_count = 0;
    int m_fd;
    TcpAddress m_peer_addr;
    bool m_is_valid;
    // 接收消息，和Logger联动
    std::string conn_msg;
public:
    // 默认构造函数
    TcpConnection(){
        m_fd = -1;
        m_peer_addr = TcpAddress();
        m_is_valid = false;
    };
    // 连接上的构造函数
    TcpConnection(int sockfd): m_fd(sockfd) {};
    ~TcpConnection(){
        if(m_is_valid){
            close(m_fd);
            std::cout << "~TcpConnection 自动关闭连接 fd= " << m_fd << std::endl;
        }
        m_is_valid = false;
    };
    // 拷贝构造函数，通过拷贝来对m_conn_count进行控制
    TcpConnection(int fd, const TcpAddress &addr){
        m_conn_count++;
        m_fd = fd;
        m_peer_addr = addr;
        m_is_valid = true;
    };
    // 这个好像没啥用，没意义吧
    TcpConnection(const TcpConnection &conn){
        m_conn_count++;
        m_fd = conn.m_fd;
        m_peer_addr = conn.m_peer_addr;
        m_is_valid = conn.m_is_valid;
    };

    static size_t get_online_count(){
        return m_conn_count;
    };

    bool is_valid() const { return m_is_valid; };

    void reset(){
        m_fd = -1;
        m_peer_addr = TcpAddress();
        m_is_valid = false;
    };

    ssize_t recv_msg(char *buf, size_t len){
        // 接收消息，自动添加null终止符
        ssize_t ret = recv(m_fd, buf, len - 1, 0);
        // [FIX] 原来 buf[ret]='\0' 写在判断之前，recv 出错返回 -1 时会越界写 buf[-1]
        if (ret <= 0) {
            return ret;
        }
        buf[ret] = '\0';
        // 输入exit自动关闭连接
        if(strcmp(buf, "exit") == 0){
            m_is_valid = false;
            close(m_fd);
            return ret;
        }
        // 打印接收到的消息
        std::cout << "recv_msg: " << buf << std::endl;
        this->conn_msg = buf;
        return ret;
    };
};

// ==================== 12.9 update：题目一 ====================

// 题目一：Server 基类 + HttpServer / EchoServer（单继承 + 多态）
class Server {
private:
    std::string m_name;
    uint16_t m_port;

public:
    Server(const std::string &name, uint16_t port) : m_name(name), m_port(port) {}

    virtual void start() const {
        std::cout << "启动 " << m_name << "，监听 " << m_port << std::endl;
    }

    virtual std::string handle(const std::string &url) const {
        (void)url; // 基类不处理 url，避免 -Wunused-parameter 警告
        return "基类无法处理请求";
    }

    void show_info() const {
        std::cout << "Server(" << m_name << ", " << m_port << ")" << std::endl;
    }

    std::string get_name() const { return m_name; }
    uint16_t get_port() const { return m_port; }

    // 题目四：友元声明（定义在 12.9/q4_friend.cpp）
    friend std::ostream& operator<<(std::ostream &os, const Server &s);
    friend class HealthChecker;
};

// 题目一第 3 步：持有基类指针，才能走派生类的虚函数
inline void run_all(Server *servers[], int n) {
    for (int i = 0; i < n; ++i) {
        servers[i]->start();
        std::cout << servers[i]->handle("/index.html") << std::endl;
    }
}

class HttpServer : public Server {
private:
    std::string m_doc_root;

public:
    HttpServer(const std::string &name, uint16_t port, const std::string &docRoot)
        : Server(name, port), m_doc_root(docRoot) {}

    void start() const override {
        std::cout << "启动 " << get_name() << "，监听 " << get_port()
                  << "，根目录 " << m_doc_root << std::endl;
    }

    std::string handle(const std::string &url) const override {
        return "GET " + url + " -> 返回 " + m_doc_root + url;
    }
};

class EchoServer : public Server {
private:
    uint16_t m_max_len;

public:
    EchoServer(const std::string &name, uint16_t port, uint16_t maxLen)
        : Server(name, port), m_max_len(maxLen) {}

    std::string handle(const std::string &url) const override {
        if (url.size() <= m_max_len) {
            return "回显: " + url;
        }
        return "回显: " + url.substr(0, m_max_len) + "...（已截断）";
    }
};



#endif