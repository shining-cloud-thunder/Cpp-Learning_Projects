#include <netinet/in.h>
#include <poll.h>
#include <unistd.h>
#include <cstdio>

// 把 revents 位掩码翻译成文字，方便观察内核到底回填了哪些位
static void show_revents(const char* tag, int ret, short revents){
    std::printf("%s: poll返回%d, revents=%#06x |", tag, ret, (unsigned short)revents);
    if (revents == 0)       std::printf(" 无事件");
    if (revents & POLLIN)   std::printf(" POLLIN(有数据可读)");
    if (revents & POLLOUT)  std::printf(" POLLOUT(可写)");
    if (revents & POLLERR)  std::printf(" POLLERR(出错)");
    if (revents & POLLHUP)  std::printf(" POLLHUP(对端挂断)");
    if (revents & POLLNVAL) std::printf(" POLLNVAL(fd无效)");
    std::printf("\n");
}

int main(){
    // events 是你请求的事件，revents 是内核回填的实际事件
    // 只有 poll 返回后 revents 才有意义，所以每次 poll 完都把它的原始值打印出来

    // 第一步：标准输出可写 —— revents 应该带 POLLOUT
    struct pollfd out_fd = {1, POLLOUT, 0};
    int ret = poll(&out_fd, 1, 1000);
    show_revents("stdout", ret, out_fd.revents);

    // 第二步：标准输入可读 —— 有数据带 POLLIN；管道EOF只有 POLLHUP；3秒没动静则返回0、revents为0
    struct pollfd in_fd = {0, POLLIN, 0};
    ret = poll(&in_fd, 1, 3000);
    show_revents("stdin ", ret, in_fd.revents);

    // 第三步：把一个已经关闭的 fd 交给 poll —— 内核回填 POLLNVAL，证明 revents 不是你填的
    close(0);
    struct pollfd bad_fd = {0, POLLIN, 0};
    ret = poll(&bad_fd, 1, 1000);
    show_revents("closed", ret, bad_fd.revents);

    // 第四步：构造“读端已关闭”的管道，再 poll 写端 —— 内核回填 POLLERR
    int pfd[2];
    if (pipe(pfd) == 0) {
        close(pfd[0]);                          // 关掉读端
        struct pollfd pipe_fd = {pfd[1], POLLOUT, 0};
        ret = poll(&pipe_fd, 1, 1000);
        show_revents("pipeWR", ret, pipe_fd.revents);
        close(pfd[1]);
    }

    return 0;
}
