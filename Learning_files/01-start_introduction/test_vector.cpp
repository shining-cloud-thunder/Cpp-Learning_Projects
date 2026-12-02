#include <iostream>
#include <vector>
#include <typeinfo>

using namespace std;

void test_print_v(vector <int> v){
    for(unsigned int i = 0; i < v.size(); i++){
        cout << v[i] << " ";
    }
    cout << endl;
}

void test_itretor(vector <int> v){
    for(std::vector<int>::iterator it = v.begin(); it != v.end(); it++){
        cout << *it << " ";
    }
    cout << endl;
}

int main(void){
    vector <int> v(10, 0);

    test_print_v(v);

    v.resize(20);

    test_print_v(v);
    return 0;
}
