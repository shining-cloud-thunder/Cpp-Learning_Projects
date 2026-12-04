#ifndef HYPESERVER_CONFIG_HPP
#define HYPESERVER_CONFIG_HPP
#include <iostream>
#include <cstring>
#include <thread>
#include <string>
#include <sstream>

extern "C" {
    #include <time.h>
}

namespace hypeserver{
    namespace config{
        int port;
        int max_connections;
        std::string log_path;
    }
    namespace Logger
    {
        enum LogLevel{
            NONE, 
            TRACE, 
            DEBUG, 
            INFO, 
            WARN, 
            ERROR, 
            FATAL
        };

        static LogLevel s_level = LogLevel::INFO;

        static void set_level(LogLevel level){
            s_level = level;
        };

        static std::string level_to_string(LogLevel s_level){
            switch(s_level){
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

        static std::string get_thread_id() {
            std::ostringstream oss;
            oss << std::this_thread::get_id();
            return oss.str();
        }

        static std::string get_timestamp(){
            std::time_t now = std::time(nullptr);
            std::tm* tm = std::localtime(&now);
            char buf[64];
            std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
            return std::string(buf);
        };

        static void trace(const std::string &msg, const std::string &file = "", int line = 0){
            FILE* log_file = fopen(config::log_path.c_str(), "a");
            if(!log_file) return;
            fprintf(log_file, "%s %s %s %s\n", get_timestamp().c_str(), level_to_string(TRACE).c_str(), get_thread_id().c_str(), msg.c_str());
            fclose(log_file);
            std::cout << get_timestamp() << " " << level_to_string(TRACE) << " " \
            << get_thread_id() << " " << msg << std::endl;
        };
        static void debug(const std::string &msg, const std::string &file = "", int line = 0){
            FILE* log_file = fopen(config::log_path.c_str(), "a");
            if(!log_file) return;
            fprintf(log_file, "%s %s %s %s\n", get_timestamp().c_str(), level_to_string(DEBUG).c_str(), get_thread_id().c_str(), msg.c_str());
            fclose(log_file);
            std::cout << get_timestamp() << " " << level_to_string(DEBUG) << " " \
            << get_thread_id() << " " << msg << std::endl;
        };
        static void info(const std::string &msg, const std::string &file = "", int line = 0){
            FILE* log_file = fopen(config::log_path.c_str(), "a");
            if(!log_file) return;
            fprintf(log_file, "%s %s %s %s\n", get_timestamp().c_str(), level_to_string(INFO).c_str(), get_thread_id().c_str(), msg.c_str());
            fclose(log_file);
            std::cout << get_timestamp() << " " << level_to_string(INFO) << " " \
            << get_thread_id() << " " << msg << std::endl;
        };
        static void warn(const std::string &msg, const std::string &file = "", int line = 0){
            FILE* log_file = fopen(config::log_path.c_str(), "a");
            if(!log_file) return;
            fprintf(log_file, "%s %s %s %s\n", get_timestamp().c_str(), level_to_string(WARN).c_str(), get_thread_id().c_str(), msg.c_str());
            fclose(log_file);
            std::cout << get_timestamp() << " " << level_to_string(WARN) << " " \
            << get_thread_id() << " " << msg << std::endl;
        };
        static void error(const std::string &msg, const std::string &file = "", int line = 0){
            FILE* log_file = fopen(config::log_path.c_str(), "a");
            if(!log_file) return;
            fprintf(log_file, "%s %s %s %s\n", get_timestamp().c_str(), level_to_string(ERROR).c_str(), get_thread_id().c_str(), msg.c_str());
            fclose(log_file);
            std::cout << get_timestamp() << " " << level_to_string(ERROR) << " " \
            << get_thread_id() << " " << msg << std::endl;
        };
        static void fatal(const std::string &msg, const std::string &file = "", int line = 0){
            FILE* log_file = fopen(config::log_path.c_str(), "a");
            if(!log_file) return;
            fprintf(log_file, "%s %s %s %s\n", get_timestamp().c_str(), level_to_string(FATAL).c_str(), get_thread_id().c_str(), msg.c_str());
            fclose(log_file);
            std::cout << get_timestamp() << " " << level_to_string(FATAL) << " " \
            << get_thread_id() << " " << msg << std::endl;
        };
        static void log(LogLevel level, const std::string &msg,
                        const std::string &file, int line) {
            if (s_level == NONE || level < s_level) return;  // 低于阈值直接丢弃
            switch (level) {
                case TRACE: trace(msg, file, line); break;
                case DEBUG: debug(msg, file, line); break;
                case INFO:  info (msg, file, line); break;
                case WARN:  warn (msg, file, line); break;
                case ERROR: error(msg, file, line); break;
                case FATAL: fatal(msg, file, line); break;
                default:    return;
            }
        }
    }
}

#endif
