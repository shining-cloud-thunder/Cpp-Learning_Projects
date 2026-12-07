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
