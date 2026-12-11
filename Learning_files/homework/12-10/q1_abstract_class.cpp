#include <netinet/in.h>
#include <poll.h>
#include <iostream>



#include <cstdlib>
#include <string>

#include "q1_abstract_class.hpp"

const int kMaxClients = 4;

int main(int argc, char** argv) {
    // 必须先检查参数个数：不带端口运行时 argv[1] 是 NULL，std::atoi(NULL) 会直接段错误
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <port>" << std::endl;
        return 1;
    }
    // atoi是什么意思？将字符转化为整数
    int port = std::atoi(argv[1]);
    int listen_fd = createListenSocket(port);   // 已给：socket / bind / listen

    Session* clients[kMaxClients];              // 定长数组 ，用于存储所有客户端的fd描述符
    for (int i = 0; i < kMaxClients; ++i) clients[i] = NULL;

    /*
    struct pollfd {
    int   fd;       // 要监视的文件描述符
    short events;   // 请求（由你填写）监视的事件集合（位掩码）
    short revents;  // 返回（由内核填写）实际发生的事件集合（位掩码）
    };
    */

    // 定义数组，用于存储所有要监视的文件描述符
    // 0号元素是 listen_fd，其他元素是客户端fd

    pollfd fds[kMaxClients + 1];

    // 这个循环体是什么意思？用于处理客户端的连接请求和数据读写
    while (true) {
        int n = 0;
        fds[n].fd = listen_fd;  
        fds[n].events = POLLIN;  
        fds[n].revents = 0;  ++n;
        // 遍历所有客户端，将就绪的客户端fd描述符添加到fds数组中
        for (int i = 0; i < kMaxClients; ++i) {
            if (clients[i] == NULL) continue;
            fds[n].fd = clients[i]->fd();   // 客户端fd描述符
            fds[n].events = POLLIN;         // 事件类型：可读
            fds[n].revents = 0;             // 就绪事件类型：0表示未就绪
            ++n;
        }

        // int poll(struct pollfd *fds, nfds_t nfds, int timeout);
        
        // 参数：
        // fds：要监视的文件描述符数组
        // nfds：数组元素个数，是
        // timeout：超时时间，毫秒

        // 返回值：
        // > 0：就绪的文件描述符数量
        // 返回值：就绪的文件描述符数量，0表示超时，-1表示错误
        // 超时：timeout = -1 表示阻塞等待，超时时间：timeout = 1000 表示 1 秒超时
        // 错误：-1 表示错误
        if (::poll(fds, n, -1) <= 0) continue;

        if (fds[0].revents & POLLIN) {
            // TODO: accept 出新 fd，找一个 clients[i] == NULL 的空槽
            //       clients[i] = new EchoSession(client_fd);   单个对象，不是数组
            //       槽位满了：close(client_fd)，打一行日志
            //
            // 提示：
            // - accept 用 sockaddr_in 接出对端地址，inet_ntop + ntohs 拼成 "127.0.0.1:53211"
            // - 想换成 UpperSession，只改 new 的那一行，下面的循环一行都不用动（要求 2）
            struct sockaddr_in client_addr;
            socklen_t client_addr_len = sizeof(client_addr);
            int client_fd = ::accept(listen_fd, (struct sockaddr*)&client_addr, &client_addr_len);
            if (client_fd < 0) continue;
            for (int i = 0; i < kMaxClients; ++i) {
                if (clients[i] == NULL) {
                    clients[i] = new EchoSession(client_fd);
                    break;
                }
                // 槽位满了：close(client_fd)，打一行日志
                if (i == kMaxClients) {
                    ::close(client_fd);
                    std::cout << "Max clients reached, close " << client_fd << std::endl;
                }
            }
        }

        int k = 1;
        for (int i = 0; i < kMaxClients; ++i) {
            if (clients[i] == NULL) continue;
            short re = fds[k].revents;
            ++k;
            if (re & (POLLIN | POLLHUP | POLLERR)) {
                clients[i]->onReadable();
                if (!clients[i]->closed()) {
                    std::string out = clients[i]->onWritable();
                    ::write(clients[i]->fd(), out.data(), out.size());
                }
            }
            if (clients[i]->closed()) {
                ::close(clients[i]->fd());
                delete clients[i];              // 单个对象
                clients[i] = NULL;
            }
        }
    }
}
