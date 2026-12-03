#include <iostream>
using namespace std;

void printNUN(int * a){
    (* a)++;
}

int main(){
#if 0
    bool flag = true;
    bool flag2 = -1;
    bool flag3 = 0;


    cout << "hello world!" << endl;
    cout << flag << " " << flag2 << " " << flag3 << endl;
    // cout << "hello world!" << endl;
    // cout << "hello world!" << endl;
#endif

#if 0
    string s1 = "hello";
    string s2 = "world";
    string s3, s4, s5;
    cin >> s3;
    cin >> s4;
    // getline(cin, s4);
    getline(cin, s5);
    cout << "s3:" << s3 << ":" << s3.length() << endl;
    cout << "s4:" << s4 << ":" << s4.length() << endl;
    cout << "s5:" << s5 << ":" << s5.length() << endl;
    // cout << s1 + " " + s2 << endl;

#endif

#if 1
    int a = 0;
    printNUN(&a);
    cout << a << endl;
#endif
}
