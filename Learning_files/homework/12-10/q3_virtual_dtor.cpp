#include "q3_virtual_dtor.hpp"

int main() {
    Base* p = new Derived;      // 单个对象
    delete p;                   // 只会打印一行 ~Base

    // TODO(第 1~5 步)：答案按题目顺序写在下面

    return 0;
}
