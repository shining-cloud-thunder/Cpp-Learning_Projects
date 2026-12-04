## 综合笔记
***
### **namespace**

namespace写进头文件，用来避免冲突， 一般只在main函数内引用std命名空间
***
### **引用传递 & 引用返回**
指针是“存地址的变量”，引用是“变量的别名” 。

1. 引用传递（看参数）

```cpp
void edit_value(int& value){ // 形参是引用
    value = 100;             // 改的就是外面的变量
}
```

参数带 `&`，才是引用传递。

2. 引用返回（看返回值）

```cpp
int& get_value(int& value){ // 返回类型是引用
    return value;
}
```
用指针时：定义一个指针变量，里面存的是原变量的地址；这个指针变量本身是独立对象，所以有自己的地址。

取别名时：引用不是新变量，也不“指向”原变量，而是原变量的另一个名字；语言层面它没有独立地址，&r 就是原变量的地址。

*** 

### **缺省函数**
使用缺省的函数时，尽量把右边的值赋好，调用时从左向右赋值

***
### **函数重载**

默认参数和重载不能靠「引用 vs 值」来区分。 要演示重载，必须是参数个数或类型明显不同。
***
### **综合练习笔记**

#### 1. 关于TCP连接成功后的recv函数的返回值
**成功时 `recv` 的返回值就是本次实际读到的字节数**，也就是拷贝进 `msg` 的长度。但它不是“一条消息的长度”，而且有三种情况要区分：

| 返回值 | 含义 |
|---|---|
| `> 0` | 本次实际读到的字节数（可能小于你请求的长度） |
| `0` | 对端正常关闭（客户端 `close` 了） |
| `-1` | 出错，具体原因看 `errno` |

几个要点：

1. 它是 `ssize_t`（有符号），所以能表示 `-1`；不要用 `size_t` 接。
2. TCP 没有消息边界。返回值 `> 0` 只表示“这次读到了这么多字节”，可能是半条消息，也可能是两条消息粘在一起。所以不能假设一次 `recv` 对应一条完整消息。
3. 如果 `msg` 不够大，读满缓冲区就返回，剩下的数据还留在内核缓冲区里，下次 `recv` 继续拿。
```cpp
    ssize_t recv_form_client(int client_fd, char* msg, size_t msg_len){
        while (1)
        {   
            ssize_t ret = recv(client_fd, msg, msg_len, 0);
            // 在msg[ret]位置添加结束符
            msg[ret] = '\0';
            // 去掉服务器发送的可能存在与末尾的换行符和回车符
            while (ret > 0 && (msg[ret - 1] == '\n' || msg[ret - 1] == '\r')) {
            msg[--ret] = '\0';
            }   
            if(ret < 0){
                m_err_msg = "recv() failed";
                return -1;
            }
            if(ret == 0){
                close(client_fd);
                stop();
                return ret;
            }
            if (std::string(msg) == "exit")
            {
                close(client_fd);
                stop();
                return ret;
            }
            local_save_permanently(msg);
        }
    }
```
