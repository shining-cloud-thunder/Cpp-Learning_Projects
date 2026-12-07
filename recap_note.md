## 综合笔记
### 注释写法

注释块三种写法：`///`、`/** ... */`、`//!`；`@` 和 `\` 前缀等价（`@brief` = `\brief`）。

#### 1. Doxygen 常用命令

**描述性**

| 命令 | 作用 |
|---|---|
| `@brief` | 一句话简介 |
| `@details` | 详细说明 |
| `@note` | 备注 |
| `@warning` | 警告，误用会出问题 |
| `@see` / `@sa` | 参见其他函数/类 |
| `@todo` | 待办 |
| `@deprecated` | 已废弃，注明替代方案 |
| `@since` / `@version` / `@date` / `@author` | 版本、日期、作者 |

**函数接口**

| 命令 | 作用 |
|---|---|
| `@param[in] name 说明` | 输入参数 |
| `@param[out] name 说明` | 输出参数 |
| `@param[in,out] name 说明` | 既读又写 |
| `@tparam T 说明` | 模板参数 |
| `@return 说明` | 返回值整体含义 |
| `@retval 0 说明` | 某个具体返回值的含义 |
| `@throw` / `@exception` | 会抛什么异常 |
| `@pre` / `@post` | 前置/后置条件 |
| `@overload` | 标记这是重载函数 |

**结构性与格式**

| 命令 | 作用 |
|---|---|
| `@file` | 文件级说明，放文件开头 |
| `@class` / `@struct` / `@enum` / `@namespace` | 类/结构体/枚举/命名空间说明 |
| `@defgroup` / `@ingroup` | 文档分组 |
| `@c word` | 行内等宽，如 `@c int` |
| `@p word` | 行内参数名 |
| `@ref symbol` | 链接到某个符号 |
| `@code ... @endcode` | 代码块 |
| `@li` | 无序列表项 |
| `@copydoc` | 复制其他函数的文档 |

#### 2. 实际记这 10 个就够

`@file`、`@brief`、`@param`、`@return`、`@note`、`@warning`、`@see`、`@todo`、`@deprecated`、`@throw`

#### 3. 模板

```cpp
/**
 * @file comprehensive_exer.hpp
 * @brief TCP 监听器与简易日志器。
 * @author xxx
 * @date 2026-12-04
 */

/**
 * @brief 接收客户端数据，按行写入日志。
 *
 * 以 '\n' 分帧，每凑齐一整行才写一条日志。
 *
 * @param[in]  client_fd 已 accept 得到的客户端 fd。
 * @param[out] msg       接收缓冲区。
 * @param[in]  msg_len   缓冲区容量（字节）。
 * @return >0 本次读到的字节数；0 对端关闭；-1 出错。
 * @note 阻塞函数，直到客户端关闭或发送 "exit"。
 * @warning msg_len 至少为 2，否则装不下 '\0'。
 * @see local_save_permanently
 */
```

枚举值用行尾 `///<` 逐条说明：

```cpp
enum LogLevel {
    NONE,   ///< 关闭日志
    INFO,   ///< 常规运行信息
    ERROR,  ///< 错误，功能已受影响
};
```

#### 4. 踩坑点

1. **注释和实体之间不能有空行**，否则 Doxygen 不认，生成的文档里没有说明。
2. `@param` 的名字必须和形参完全一致，否则 Doxygen 会报警告。
3. 注释别只把函数名翻译一遍（`// generate log message` 属于噪音），应写「为什么」或「有什么约定」，比如 `// 输出格式：[时间] [级别] [内容]`。
4. 同一文件别混用 `///`（接口文档）和 `//`（实现说明），定一个规矩。

#### 5. 其他语言的对应写法

- JSDoc / TSDoc（JS/TS）：`@param {string} name`、`@returns`、`@typedef`、`@deprecated`
- Javadoc（Java）：`@param`、`@return`、`@throws`、`@see`
- Python（Sphinx）：`:param name:`、`:return:`、`:raises:`（或 Google/NumPy 风格 docstring）
- Rust：`///` 里直接写 Markdown，用 `# Examples`、`# Panics` 段落

***

### **namespace**

#### 0.1. ScriptKit
1. ScriptKit 使用Makefile内的target快捷键进行编译和调试，任务名的head char必须是字母或下划线

```cpp
^[a-zA-Z_][0-9a-zA-Z_]*$ // 正则规则
```

#### 0.2. Debug files configuration(launch.json+tasks.json)
- `launch.json` 的`preLaunchTask` ==`tasks.json` 的`label`
- `launch.json` 的`program` ==`tasks.json` 里`-o` 后面的路径
- `${file}` 表示「你当前打开的文件」，因此打开哪个`.cpp` 文件，就会编译哪个文件
- 其他都是格式要求或外观设置。 这两份配置基本不用改 ：换目录、换文件时，IDE 会自动填入路径。

``` json
// launch.json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "调试当前文件 (g++)", // 调试配置的名称
            "type": "cppdbg", // lldb 如果是另一个插件
            "request": "launch",
            // find binary file
            "program": "${fileDirname}/${fileBasenameNoExtension}", 
            "args": [],
            "stopAtEntry": false,
            "cwd": "${fileDirname}",
            "environment": [],
            "externalConsole": false,
            "MIMode": "gdb",
            "miDebuggerPath": "/usr/bin/gdb",
            "setupCommands": [
                {
                    "description": "启用 gdb 美化打印",
                    "text": "-enable-pretty-printing",
                    "ignoreFailures": true
                }
            ],
            // launch.json 里的 preLaunchTask 会自动调用 tasks.json 里与label匹配的任务
            "preLaunchTask": "build: debug 当前文件"
        }
    ]
}

```
```json
// tasks.json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "build: debug 当前文件",
            "type": "shell",
            "command": "g++",
            "args": [
                "-g",
                "-O0",
                "-std=c++17",
                "-Wall",
                "-Wextra",
                "-Wpedantic",
                "${file}",
                "-o",
                "${fileDirname}/${fileBasenameNoExtension}"
            ],
            "options": {
                "cwd": "${fileDirname}"
            },
            "problemMatcher": [
                "$gcc"
            ],
            "group": {
                "kind": "build",
                "isDefault": true
            },
            "presentation": {
                "reveal": "silent",
                "panel": "shared",
                "clear": true
            }
        }
    ]
}

```


### **1. namespace**

namespace写进头文件，用来避免冲突， 一般只在main函数内引用std命名空间。


### **2. 引用传递 & 引用返回**
指针是“存地址的变量”，引用是“变量的别名” 。

#### 2.1. 引用传递（看参数）
1. 引用传递（看参数）

```cpp
void edit_value(int& value){ // 形参是引用
    value = 100;             // 改的就是外面的变量
}
```

参数带 `&`，才是引用传递。

#### 2.2. 引用返回（看返回值）
2. 引用返回（看返回值）

```cpp
int& get_value(int& value){ // 返回类型是引用
    return value;
}
```
用指针时：定义一个指针变量，里面存的是原变量的地址；这个指针变量本身是独立对象，所以有自己的地址。

取别名时：引用不是新变量，也不“指向”原变量，而是原变量的另一个名字；语言层面它没有独立地址，&r 就是原变量的地址。


### **3. 缺省函数**
使用缺省的函数时，尽量把右边的值赋好，调用时从左向右赋值

### **4. 函数重载**

只要它们的参数列表不同即可，判定规则：
- 参数个数不同
- 参数类型不同
- 参数顺序不同


### **5. 非阻塞 I/O**
把文件描述符设为非阻塞后，调用同样的 `read` / `recv` / `write`，如果数据没准备好（写方向是内核缓冲区已满），系统调用不会阻塞等待，而是立即返回 `-1`，并把 `errno` 置为 `EAGAIN` 或 `EWOULDBLOCK`（Linux 上两者是同一个值）。程序可以继续做别的事，通常配合 select/poll/epoll/kqueue 等多路复用使用。

### **6. 类的成员访问权限**

类内成员的默认访问权限由定义时用的关键字决定：`class` 默认是 `private`，`struct` 默认是 `public`。默认私有和显式私有的成员在类外都不能直接访问，只能通过类提供的 `public` 成员函数。

| 对比项 | `public` | `private` |
| :--- | :--- | :--- |
| 谁能访问 | 任何代码（类外、类内、派生类都可） | 只有本类的成员函数和友元 |
| 对外接口 | 是类的对外接口 | 是类的内部实现细节 |
| 派生类 | 派生类可以直接访问 | 派生类不能直接访问，只能通过基类的 `public` / `protected` 接口 |


### **7. 进程的内存布局**

一个进程看到的是一片连续的虚拟地址空间，实际被切成权限和生命周期各不相同的几段：

![进程虚拟地址空间分段](pics/process_virtual_memory_segments.svg)

- **.text / .rodata**：只读，分别放机器指令和字符串常量
- **.data / .bss**：全局与静态变量；前者占文件空间，后者加载时由内核清零
- **heap**：`malloc` / `new` 动态分配，向上（高地址）增长
- **stack**：局部变量、函数参数、返回地址所在的调用帧，向下（低地址）增长
- **共享库 / mmap**：`libc.so` 等动态库和文件映射
- **内核空间**：用户态不可访问，只能通过系统调用进入

栈和堆相向增长，中间的空闲区被占满就是栈溢出或内存耗尽。

物理层再往下一层：地址按**字节**编址，内存按 **4KB 页**经页表映射，CPU 与内存之间按 **64B cache line** 搬运。


### **100. 综合练习笔记**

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
    // msg_len 是缓冲区总容量，必须 >= 1
    ssize_t recv_form_client(int client_fd, char* msg, size_t msg_len){
        while (1)
        {   
            // 原稿写的是 msg_len，读满时 ret == msg_len，
            // 后面 msg[ret] = '\0' 就会越界，因此最多只读 msg_len - 1 字节
            ssize_t ret = recv(client_fd, msg, msg_len - 1, 0);
            // 必须先判断返回值再操作 msg：ret == -1 时缓冲区里没有有效数据，
            // 此时写 msg[ret] 等于写 msg[-1]，是越界写
            if(ret < 0){
                m_err_msg = "recv() failed";
                return -1;
            }
            if(ret == 0){
                close(client_fd);
                stop();
                return ret;
            }
            msg[ret] = '\0'; // 此时 ret <= msg_len - 1，写入合法
            // 去掉服务器发送的可能存在于末尾的换行符和回车符
            while (ret > 0 && (msg[ret - 1] == '\n' || msg[ret - 1] == '\r')) {
                msg[--ret] = '\0';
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