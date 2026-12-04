#include <iostream>

namespace hypeserver{
    namespace config{
        int port;
        int max_connections;
        std::string log_path;
        void print(){
            std::cout << "port: " << port << std::endl;
            std::cout << "max_connections: " << max_connections << std::endl;
            std::cout << "log_path: " << log_path << std::endl;
        }
    }
}

int main(){
    using namespace hypeserver::config;
    port = 9001;
    max_connections = 10000;
    log_path = "server.log";
    print();
    return 0;
}

