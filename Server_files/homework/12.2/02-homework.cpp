#include "02-homework.hpp"

int main(){
    using namespace hypeserver::Logger;
    hypeserver::config::log_path = "./log.txt";   // 日志文件路径必须赋值
    log(LogLevel::INFO, "Hello, World!", __FILE__, __LINE__);
    return 0;
}