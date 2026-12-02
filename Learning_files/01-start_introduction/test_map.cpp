#include <iostream>
#include <cstring>
#include <map>

int main(){
    std::map<std::string, int> test_map;
    test_map["a"] = 1;
    test_map["b"] = 2;
    std::cout << test_map["a"] << std::endl;

    for(std::map<std::string, int>::iterator it = test_map.begin(); it != test_map.end(); it++){
        std::cout << it->first << " " << it->second << std::endl;
    }
    return 0;
}