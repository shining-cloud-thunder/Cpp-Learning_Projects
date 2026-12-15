#include "config_loader.hpp"

#include <iostream>

static void printConfig(const ServerConfig &cfg) {
    std::cout << "port     = " << cfg.port << std::endl;
    std::cout << "maxConn  = " << cfg.maxConn << std::endl;
    std::cout << "logPath  = " << cfg.logPath << std::endl;
    std::cout << "logLevel = " << cfg.logLevel << std::endl;
}

int main() {
    std::string err;

    // 1) 题目给的测试文件：第 6 行未知项、第 7 行格式错误
    std::cout << "=== 1) conf/server.conf（故意带错误行）===" << std::endl;
    ServerConfig bad;
    if (!ConfigLoader::load("conf/server.conf", bad, err)) {
        // 题目要求第 7 行返回 false，所以这里打印失败而不是成功
        std::cout << "[结果] 读取失败：" << err << std::endl;
    }

    // 2) 正常文件：四个 key 全部命中
    std::cout << "=== 2) conf/server_valid.conf（正常文件）===" << std::endl;
    ServerConfig good;
    if (ConfigLoader::load("conf/server_valid.conf", good, err)) {
        std::cout << "读取 conf/server_valid.conf 成功" << std::endl;
        std::cout << "有效配置 4 条" << std::endl;   // port / maxConn / logPath / logLevel
        printConfig(good);
    } else {
        std::cout << "[结果] 读取失败：" << err << std::endl;
    }

    // 3) 文件不存在：必须给出提示，不能崩
    std::cout << "=== 3) 文件不存在 ===" << std::endl;
    ServerConfig missing;
    ConfigLoader::load("conf/not_exist.conf", missing, err);
    std::cout << "[结果] " << err << std::endl;

    return 0;
}
