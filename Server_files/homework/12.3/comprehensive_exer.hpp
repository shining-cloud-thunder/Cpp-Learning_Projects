#ifndef comprehensive_exer_HPP
#define comprehensive_exer_HPP

#include <string>
#include <cstdint>
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <chrono>
#include <cstring>

class Logger{
    private:
        std::string m_log_level;
        std::string m_log_time;
        std::string m_log_msg;
        std::string m_log_file = "log.txt";
    public:
        // get log level
        enum LogLevel{
            NONE, 
            TRACE, 
            DEBUG, 
            INFO, 
            WARN, 
            ERROR, 
            FATAL
        };

        static std::string level_to_string(LogLevel level){
            switch(level){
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

        void set_level(LogLevel level){
            m_log_level = level_to_string(level);
        };

        // get log timestamp
        std::string get_timestamp(){
            auto now = std::chrono::system_clock::now();
            std::time_t t = std::chrono::system_clock::to_time_t(now);
            std::tm tm = *std::localtime(&t);   
            char buf[64];
            std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
            return std::string(buf);
        }
        
        // generate log message
        std::string generate_log_msg(const std::string& msg){
            return "[" + get_timestamp() + "] " + \
            "[" + m_log_level + "] " + \
            "[" + msg + "]";
        }

        // *entry: update log file
        int update_log_file(LogLevel level, const std::string& msg){
            m_log_level = level_to_string(level);
            set_level(level);
            FILE* fp = fopen(m_log_file.c_str(), "a");
            if(fp == nullptr){
                m_log_msg = "fopen log file failed";
                return -1;
            }
            // write log message to file
            fprintf(fp, "%s\n", generate_log_msg(msg).c_str());
            fclose(fp);
            return 0;
        }
        
};

class TcpAddress{
    private:
        std::string ip;
        uint16_t m_port;

    public:
        void set_ip(const std::string& ip){
            this->ip = ip;
        }
        void set_port(uint16_t port){
            this->m_port = port;
        }
        std::string get_ip(){
            return ip;
        }
        uint16_t get_port(){
            return m_port;
        }
        void init_addr(const std::string& ip, uint16_t port){
            set_ip(ip);
            set_port(port);
        }
        void init_addr_default_ip(uint16_t port, const std::string& ip = "0.0.0.0"){
            set_ip(ip);
            set_port(port);
        }
        // default parameter function & function overload
        void init_addr_default(const std::string& ip = "0.0.0.0", uint16_t port = 9001){
            set_ip(ip);
            set_port(port);
        }
        void print_addr(){
            std::cout << "listen_addr: " << get_ip() << ", Port: " << get_port() << std::endl;
        }
        // string operation
        std::string to_string(){
            return "IP: " + ip + ", Port: " + std::to_string(m_port);
        }
};

class TcpListener {
    private:

    int m_listen_fd;       
    TcpAddress m_addr;
    Logger m_logger;
    std::string m_err_msg; 
    int m_backlog;

    public:
    bool init(uint16_t port = 9001, const std::string& ip = "0.0.0.0", int backlog = 128){
        m_addr.init_addr_default_ip(port, ip);
        m_backlog = backlog;
        return true;
    };
    // bind + listen
    bool start(){
        int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
        if(sock_fd < 0){
            m_err_msg = "socket_fd create failed";
            return false;
        }
        m_listen_fd = sock_fd;
        std::cout << "socket_fd init success" << std::endl;

        // bind
        struct sockaddr_in sockaddr;
        sockaddr.sin_family = AF_INET;
        sockaddr.sin_addr.s_addr = inet_addr(m_addr.get_ip().c_str());
        sockaddr.sin_port = htons(m_addr.get_port());
        if(bind(m_listen_fd, (struct sockaddr*)&sockaddr, sizeof(sockaddr)) < 0){
            m_err_msg = "bind() failed";
            return false;
        }
        std::cout << "bind success" << std::endl;

        // listen
        if(listen(m_listen_fd, m_backlog) < 0){
            m_err_msg = "listen() failed";
            return false;
        }
        std::cout << "listen success" << std::endl;
        return true;
    };
    
    int accept_client(TcpAddress& client_addr){
        struct sockaddr_in sockaddr;
        socklen_t client_addr_size = sizeof(sockaddr);
        int client_fd = accept(m_listen_fd, (struct sockaddr*)&sockaddr, &client_addr_size);
        if(client_fd < 0){
            m_err_msg = "accept() failed";
            return -1;
        }
        client_addr.set_ip(inet_ntoa(sockaddr.sin_addr));
        client_addr.set_port(ntohs(sockaddr.sin_port));
        return client_fd;
    };

    ssize_t recv_form_client(int client_fd, char* msg, size_t msg_len){
        while (1)
        {   
            ssize_t ret = recv(client_fd, msg, msg_len, 0);
            msg[ret] = '\0';
            // remove trailing newline character
            while (ret > 0 && (msg[ret - 1] == '\n' || msg[ret - 1] == '\r')) {
                msg[--ret] = '\0';
            }   
            if(ret < 0){
                m_err_msg = "recv() failed";
                return -1;
            }
            if(ret == 0){
                close(client_fd);
                stop();
                return ret;
            }
            if (std::string(msg) == "exit")
            {
                close(client_fd);
                stop();
                return ret;
            }
            local_save_permanently(msg);
        }
    }

    int local_save_permanently(const std::string& msg){
        return m_logger.update_log_file(Logger::INFO, msg);
    }

    ssize_t send_to_client(int client_fd, const char* resp = "hello client, anything else want to be known?\n"){
        ssize_t ret = send(client_fd, resp, strlen(resp), 0);
        if(ret < 0){
            m_err_msg = "send() failed";
            return -1;
        }
        return ret;
    };

    ssize_t send_to_client(int client_fd, const std::string& resp){
        return send_to_client(client_fd, resp.c_str());
    };
    
    std::string get_listen_str(){
        return m_addr.to_string();
    }; 
    std::string get_last_error() 
    {
        return m_err_msg;
    }
    
    void stop(){
        close(m_listen_fd);
        m_listen_fd = -1;
    }; 
};

#endif // !comprehensive_exer_HPP
