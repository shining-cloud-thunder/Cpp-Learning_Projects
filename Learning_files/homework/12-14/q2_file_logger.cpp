#include "file_logger.hpp"

#include <iostream>

int main() {
    FileLogger logger;
    if (!logger.open("logs/hyper.log")) {
        std::cout << "[错误] 无法打开日志文件 logs/hyper.log" << std::endl;
        return 1;
    }

    // 每次运行写 3 行；连续运行两次后文件应该是 6 行（app 模式的关键验证）
    logger.log(1, "服务器启动");
    logger.log(1, "配置加载完成：port=9090 maxConn=128");
    logger.log(3, "配置文件缺少 logPath，使用默认值");

    logger.close();
    return 0;
}
