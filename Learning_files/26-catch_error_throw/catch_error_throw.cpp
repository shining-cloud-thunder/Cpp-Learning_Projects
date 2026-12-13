#include <exception>
#include <iostream>

/*
实现操作 Icd屏幕:打开设备文件后进行内存映射
1.open打开失败抛出异常提示
2.mmap有问题的时候关闭设备文件(close)
3，比如操作屏幕越界就应该让其解除映射(munmap)
设定打开错误的Icd屏幕设备文件或内存映射失败就关闭设备文件
*/

/*
一、try-throw-catch 机制
C++ 所有异常处理都依赖三个关键字，用法简单固定：
    try：包裹可能出错的代码，用来监控异常
    throw：主动抛出异常（触发错误）
    catch：捕获抛出的异常，处理错误、打印提示
所有 C++ 标准异常都继承自 std::exception 基类，自带 what()
方法，用于返回错误描述信息，这是自定义异常的核心依托。 二、自定义异常核心原理 只需记住：自定义异常 =
继承标准异常类 + 重写报错方法。 推荐两个专用的标准父类，不用直接继承最底层的
std::exception，更规范、少报错： std::logic_error：代码逻辑错误（参数错误、数值越界等，新手最常用）
    std::runtime_error：程序运行时突发错误（文件打开失败、网络异常等）
自定义异常最简规则：重写 what() const noexcept 方法，用于返回自定义错误信息。


*/

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main() {
    int fd = -1;
    void *fb = MAP_FAILED;
    try {
        fd = open("/dev/fb0", O_RDWR);
        if (fd < 0)
            throw std::runtime_error("open device file failed"); // ① 打开失败
        fb = (int*)mmap(nullptr, 1024, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        if (fb == MAP_FAILED)
        throw std::runtime_error("mmap failed"); // ② 映射失败  
        munmap(fb, 1024);
        // ... 操作屏幕，越界时 throw（③）
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        if (fb != MAP_FAILED)
            munmap(fb, 1024);
        if (fd >= 0)
            close(fd);
    }
    std::cout << "Program exit" << std::endl;
    close(fd);

    return 0;
}
