// 给你两个二进制字符串 a 和 b ，以二进制字符串的形式返回它们的和。

// 示例 1：

// 输入:a = "11", b = "1"
// 输出："100"
// 示例 2：

// 输入：a = "1010", b = "1011"
// 输出："10101"
 

// 提示：

// 1 <= a.length, b.length <= 104
// a 和 b 仅由字符 '0' 或 '1' 组成
// 字符串如果不是 "0" ，就不含前导零

#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    int binarytodecimal(string binary_string){
        int decimal = 0;
        for(int i = 0; i < binary_string.length(); i++){
            decimal = decimal * 2 + (binary_string[i] - '0');
        }
        return decimal;
    }

    string decimaltobinary(int decimal){
        string binary = "";
        while(decimal > 0){
            binary = to_string(decimal % 2) + binary;
            decimal /= 2;
        }
        return binary;
    }

    string addBinary(string a, string b) {
        int decimal_a = binarytodecimal(a);
        int decimal_b = binarytodecimal(b);
        int decimal_sum = decimal_a + decimal_b;
        return decimaltobinary(decimal_sum);
    }
};

int main(){
    Solution s;
    cout << s.addBinary("1111", "1111") << endl;
    return 0;
}