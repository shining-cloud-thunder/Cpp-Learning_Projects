#pragma once

#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

class FileLogger {
public:
    // app：追加写，不会截断已有内容
    bool open(const std::string &path) {
        m_path = path;
        m_out.open(path, std::ios::out | std::ios::app);
        return m_out.is_open();
    }

    bool isOpen() const { return m_out.is_open(); }
    int lineCount() const { return m_lines; }

    void log(int level, const std::string &msg) {
        if (!m_out.good()) {
            std::cout << "[日志] 写入失败" << std::endl;
            return;
        }
        m_out << "[" << now() << "][" << levelName(level) << "] " << msg << std::endl;
        ++m_lines;
    }

    void close() {
        if (m_out.is_open()) {
            m_out.close();
        }
        std::cout << "日志已关闭，本次写入 " << m_lines << " 行" << std::endl;
    }

private:
    static std::string levelName(int level) {
        switch (level) {
        case 1: return "INFO";
        case 2: return "WARN";
        case 3: return "ERROR";
        default: return "UNKNOWN";
        }
    }

    static std::string now() {
        std::time_t t = std::time(nullptr);
        std::tm tm = *std::localtime(&t);
        char buf[32];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
        return std::string(buf);
    }

    std::ofstream m_out;
    std::string m_path;
    int m_lines = 0;
};
