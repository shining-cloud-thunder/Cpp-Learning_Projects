#include "session_pool.hpp"

#include <iostream>

int main() {
    SessionPool pool;

    const int fds[] = {3, 4, 5};
    const char *names[] = {"alice", "bob", "carl"};
    for (int i = 0; i < 3; ++i) {
        if (pool.add(fds[i], names[i])) {
            std::cout << "加入 fd=" << fds[i] << " " << names[i] << std::endl;
        }
    }
    std::cout << "当前会话数：" << pool.size() << std::endl;

    // 重复 fd：add 内部查重后拒绝
    if (!pool.add(3, "dup")) {
        std::cout << "重复 fd=3 被拒绝" << std::endl;
    }

    // 删除 fd=4：unique_ptr 析构，打印“会话 fd=4 释放”
    pool.remove(4);
    std::cout << "当前会话数：" << pool.size() << std::endl;

    Session *s = pool.find(5);
    std::cout << "find fd=5 -> " << (s ? s->name() : "未找到") << std::endl;
    s = pool.find(9);
    std::cout << "find fd=9 -> " << (s ? s->name() : "未找到") << std::endl;

    std::cout << "（退出）" << std::endl;
    // 离开作用域：池里的 unique_ptr 依次析构，打印剩余会话释放
    return 0;
}
