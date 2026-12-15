#include <iostream>
#include <string>
#include <chrono>
#include <ctime>
#include <fstream>
#include <memory>
class Logger {
private:
    std::string m_log_level, m_log_time, m_log_msg;
    // [FIX] 原来只声明不定义，链接时报 undefined reference；头文件里补 inline 定义并给初值
    inline static std::string m_log_file = "log.txt";

    // 构造私有：外部不能自己 new，只能通过 getInstance() 拿唯一实例
    Logger ()  = default;
    /// @brief copy constructor delete!
    // 拷贝构造函数删除，防止创建副本
    Logger(const Logger&) = delete;
    /// @brief copy assignment operator delete!
    // 拷贝赋值运算符删除，防止创建副本
    Logger &operator=(const Logger&) = delete;
    // 析构保持私有：外部不能 delete，但成员函数内的局部 static 对象仍能正常析构
    ~Logger() = default;

public:
    // Meyer 单例核心：函数内的局部 static
    // 1. 懒汉：第一次调用到这里才构造，不调用就不创建
    // 2. 线程安全：C++11 起局部 static 的初始化由编译器加锁保证，多线程首次调用也只构造一次
    // 3. 自动析构：拥有静态存储期，main 结束后由运行时析构，不需要手写 delete
    static Logger &getInstance() {
        static Logger instance;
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

int main(){
    // 实例的生命周期由 Meyers 单例自己管理，不需要再用智能指针包一层
    Logger &my_logger = Logger::getInstance();
    my_logger.log(Logger::LogLevel::INFO, "this is info log");

    return 0;
}
