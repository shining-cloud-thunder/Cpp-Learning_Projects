#include <iostream>

namespace hypeserver{
    namespace config{
        int port = 9001;
        int max_connecitions = 10000;
        std::string log_path = "server.log";
    }
}

using namespace std;

int main()
{
    int a, b;
    cin >> a >> b;
    cout << a + b << endl;
    return 0;
}