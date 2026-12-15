#pragma once

#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

// 服务器配置：所有字段都有默认值，读到的 key 覆盖默认值
struct ServerConfig {
    std::uint16_t port = 8080;
    int maxConn = 64;
    std::string logPath = "logs/server.log";
    int logLevel = 1;
};

class ConfigLoader {
public:
    // 成功返回 true；失败时把原因写进 errMsg 并返回 false
    static bool load(const std::string &path, ServerConfig &out, std::string &errMsg) {
        std::ifstream fin(path);
        if (!fin.is_open()) {
            errMsg = "无法打开文件：" + path;
            return false;
        }

        std::string line;
        int lineNo = 0;
        while (std::getline(fin, line)) {
            ++lineNo;

            // 空行、第一个非空白字符是 # 的注释行：跳过，但行号照常累加
            const std::size_t first = line.find_first_not_of(" \t");
            if (first == std::string::npos || line[first] == '#') {
                continue;
            }

            const std::size_t eq = line.find('=');
            if (eq == std::string::npos) {
                errMsg = "第 " + std::to_string(lineNo) + " 行：格式错误，应为 key = value";
                return false;
            }

            std::string key = line.substr(0, eq);
            std::string value = line.substr(eq + 1);
            trim(key);
            trim(value);

            if (key == "port") {
                out.port = static_cast<std::uint16_t>(std::stoi(value));
            } else if (key == "maxConn") {
                out.maxConn = std::stoi(value);
            } else if (key == "logPath") {
                out.logPath = value;
            } else if (key == "logLevel") {
                out.logLevel = std::stoi(value);
            } else {
                // 未知配置项只警告，不中断
                std::cout << "[警告] 第 " << lineNo << " 行：未知配置项 " << key << std::endl;
            }
        }
        return true;
    }

private:
    static void trim(std::string &s) {
        const std::size_t begin = s.find_first_not_of(" \t");
        if (begin == std::string::npos) {
            s.clear();
            return;
        }
        const std::size_t end = s.find_last_not_of(" \t");
        s = s.substr(begin, end - begin + 1);
    }
};
