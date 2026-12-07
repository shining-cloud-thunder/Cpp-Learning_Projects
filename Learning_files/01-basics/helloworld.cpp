#include <iostream>
#include <ctime>

using namespace std;

static std::string get_timestamp(){
    std::time_t now = std::time(nullptr);
    std::tm* tm = std::localtime(&now);

    char buf[64];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
    std::cout << buf << std::endl;  // 2025-12-03 14:30:00
};
int main(){
    cout << "hello world!" << endl;
    cout << get_timestamp() << endl;
    return 0;
}
