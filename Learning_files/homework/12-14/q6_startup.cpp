#include "config_loader.hpp"
#include "file_logger.hpp"
#include "session_pool.hpp"

#include <iostream>
#include <string>

int main(int argc, char *argv[]) {
    // 默认用正常配置；也可以传路径覆盖，方便验证“配置文件不存在”的分支
    const std::string confPath = argc > 1 ? argv[1] : "conf/server_valid.conf";

    ServerConfig cfg;
    std::string err;
    if (!ConfigLoader::load(confPath, cfg, err)) {
        std::cout << "[启动失败] 无法打开配置文件：" << err << std::endl;
        return 1;
    }
    std::cout << "[启动] 读取配置 " << confPath << std::endl;

    FileLogger logger;
    if (!logger.open(cfg.logPath)) {
        std::cout << "[启动失败] 无法打开日志文件 " << cfg.logPath << std::endl;
        return 1;
    }
    std::cout << "[启动] 日志文件 " << cfg.logPath << " 已打开" << std::endl;
    std::cout << "[监听] 0.0.0.0:" << cfg.port
              << "，最大连接 " << cfg.maxConn << std::endl;

    logger.log(1, "服务器启动");
    logger.log(1, "配置加载完成：port=" + std::to_string(cfg.port) +
                      " maxConn=" + std::to_string(cfg.maxConn));

    {
        SessionPool pool;
        const int fds[] = {3, 4};
        const char *names[] = {"alice", "bob"};
        for (int i = 0; i < 2; ++i) {
            if (pool.add(fds[i], names[i])) {
                std::cout << "[会话] fd=" << fds[i] << " " << names[i] << " 接入" << std::endl;
                logger.log(1, "fd=" + std::to_string(fds[i]) + " " + names[i] + " 接入");
            }
        }

        std::size_t alive = 0;
        for (std::size_t i = 0; i < SessionPool::kMax; ++i) {
            if (pool.at(i)) {
                ++alive;
            }
        }
        std::cout << "[广播] hello 发给 " << alive << " 个会话" << std::endl;
        logger.log(1, "广播 hello 给 " + std::to_string(alive) + " 个会话");
    }   // 池离开作用域：unique_ptr 自动释放所有会话

    logger.log(1, "服务器退出");
    logger.close();
    return 0;
}
