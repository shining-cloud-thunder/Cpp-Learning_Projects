#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> vec (5);
    for (int num : vec) {
        cout << num << endl;
    }
    return 0;
}