#include <iostream>
#include <set>
using namespace std;

int main(void){
    set<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    for(auto it = s.begin(); it != s.end(); it++){
        cout << *it << endl;
    }
    cout << (s.find(4) != s.end()) << endl;
    // cout << ( s.find(4) != s.end()) << endl;
    return 0;

}

