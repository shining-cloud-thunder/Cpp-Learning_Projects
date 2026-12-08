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
### **0. 环境与工具**
- **plugin: ScriptKit, make&shell, clangd, CodeLLDB**

#### 0.1. ScriptKit
1. ScriptKit 使用Makefile内的target快捷键进行编译和调试，任务名的head char必须是字母或下划线

```cpp
^[a-zA-Z_][0-9a-zA-Z_]*$ // 正则规则
```

#### 0.2. Debug files configuration(launch.json+tasks.json)
- `launch.json` 的`preLaunchTask` ==`tasks.json` 的 `label`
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


### **1. C++ 基础**

#### 1.2. 引用传递 & 引用返回

指针是“存地址的变量”，引用是“变量的别名” 。

用指针时：定义一个指针变量，里面存的是原变量的地址；这个指针变量本身是独立对象，所以有自己的地址。

取别名时：引用不是新变量，也不“指向”原变量，而是原变量的另一个名字；语言层面它没有独立地址，&r 就是原变量的地址。

##### 声明语法

`&` 写在**类型后面**就是引用，空格位置不影响语义：

```cpp
A& r = obj;        // 推荐写法：类型就叫 A&
A &r = obj;        // 等价
A&my_instance = A::getInstance();   // 等价
```

读作“`r` 是 `A` 的引用”，`r` 只是 `obj` 的外号，不会产生副本。

- 必须**声明时初始化**：`A& r;` 编译不过，因为引用必须一出生就绑定。
- **不能改绑**：`r = other;` 是把 `other` 的值赋给原对象，不是让 `r` 改指向 `other`。
- 同一个符号有两种身份：**声明里** `A& r` 是引用；**表达式里** `&obj` 是取地址。
- 别名的别名不存在：`A& r2 = r1;` 里 `r2` 直接绑定同一个对象，不是二级间接（`A&&` 是右值引用，另一回事）。

##### 引用 vs 指针

| 对比项 | 指针 `A*` | 引用 `A&` |
| :--- | :--- | :--- |
| 是否独立对象 | 是，自己占内存、有自己的地址 | 不是，只是别名，没有独立存储 |
| 能否为空 | 可以 `nullptr` | 不能，不存在空引用 |
| 能否改指向 | 可以 | 不能，绑定后终身不变 |
| 访问成员 | `p->f()` | `r.f()` |
| 能否 `delete` | 可以 | 不能 |
| 必须初始化 | 不必须 | 必须 |
| 取地址 | `&p` 得到指针变量自己的地址 | `&r` 得到**原对象**的地址 |

##### const 引用

```cpp
void f(const A& a);   // 只读别名：不复制，也不能通过 a 修改原对象
```

因为不复制、又避免了指针的空值和 `delete` 问题，**传大对象参数默认用 `const A&`**。

- 调用方也必须用引用（或指针）接住，用值接会触发拷贝：`int& x = get_value(v);`
- 返回引用的安全前提：**被引用的对象必须活得比引用久**。
  - 安全：返回 `static` 对象、全局对象、引用参数本身、`*this`
  - 危险：返回局部变量的引用 → 悬垂引用（未定义行为，`-Wreturn-local-addr`）

#### 1.3. 缺省参数
使用缺省的函数时，尽量把右边的值赋好，调用时从左向右赋值

#### 1.4. 函数重载

只要它们的参数列表不同即可，判定规则：
- 参数个数不同
- 参数类型不同
- 参数顺序不同

#### 1.5. static

一句话：**`static` 就是“不让它随作用域消失”**——函数内的活到程序结束，类内的所有对象共用，全局的只在本文件露脸。

| 位置 | 改变什么 | 典型用途 |
| :--- | :--- | :--- |
| 全局作用域 | 链接性（只在当前 `.cpp` 可见） | 隐藏实现细节，避免重名 |
| 类内 | 归属（属于类，不属于对象）+ 静态存储期 | 对象计数、单例、工具函数 |
| 函数内 | 存储期（从栈变成静态），作用域不变 | 调用计数、懒初始化、单例 |

- 存储位置：有非零初值在 `.data`，零初始化在 `.bss`，程序全程有效，不在栈上。
- 函数内 `static` 只初始化一次，C++11 起该初始化是线程安全的；有析构函数时在 `main` 返回后才析构。
- 类内 `static` 数据成员在类内只是声明，必须在类外定义一次（C++17 起可写 `inline static`）。
- 类内 `static` 受 `public` / `private` 控制，这是它比全局变量安全的地方。
- 类内 `static` 数据成员的**类外定义**（如 `A A::m_instance;`）访问检查在类的作用域内进行，所以可以调用私有的构造 / 析构——这是少数几个“类外也能访问私有成员”的场合。

> ### **【死记】非静态 `const` 成员必须初始化；`static` 数据成员要么类外定义，要么加 `inline` 直接定义（C++17）。**
>
> 两个维度互相独立、可以叠加——`static` 决定**这份数据归谁**，`const` 决定**能不能改**。
>
> |  | 非 `const` | `const` |
> | :--- | :--- | :--- |
> | **非 `static`**（每个对象一份） | 声明处给默认值，或构造函数初始化列表 | **必须**初始化：声明处默认值 或 初始化列表；**不能**在构造函数体里赋值 |
> | **`static`**（全类一份） | 类外定义一次，或 `inline static` | 同上，走 `static` 规则，`inline static const int k = 128;` 一行搞定 |
>
> - 「要么类外定义、要么 `inline`」**只针对数据成员**；静态成员函数在类内直接写就行，不用补任何定义。
> - 修饰**成员函数**的 `const`（如 `bool is_valid() const;`）是另一回事，表示「这个函数不修改对象」，和 `const` 成员变量无关。
> - 真正导致 `undefined reference` 的是「**只声明、连初值都没有**」，而不只是「没写类外定义」：`static const int k;` 必然报错，`static const int k = 128;` 在不取地址时常常能过。


### **2. 类与对象**
#### 2.1. 类的成员访问权限

类内成员的默认访问权限由定义时用的关键字决定：`class` 默认是 `private`，`struct` 默认是 `public`。默认私有和显式私有的成员在类外都不能直接访问，只能通过类提供的 `public` 成员函数。

| 对比项 | `public` | `private` |
| :--- | :--- | :--- |
| 谁能访问 | 任何代码（类外、类内、派生类都可） | 只有本类的成员函数和友元 |
| 对外接口 | 是类的对外接口 | 是类的内部实现细节 |
| 派生类 | 派生类可以直接访问 | 派生类不能直接访问，只能通过基类的 `public` / `protected` 接口 |

#### 2.2. 构造函数和析构函数

构造函数管对象的“出生”，析构函数管对象的“死亡”，两者配对负责一个对象占用的资源。

##### 1. 构造函数

- 名字与类名相同，没有返回类型（连 `void` 都不写）
- 创建对象时由编译器自动调用，不能手动调用
- 可以重载（参数列表不同）
- 一旦自己写了带参构造，编译器就不再自动生成默认构造函数

```cpp
class m_dynamic_arr{
public:
    // 冒号后面是初始化列表
    m_dynamic_arr(int capacity, int init_val)
        : capacity(capacity), init_val(init_val){ }
};
```

**初始化列表 ≠ 函数体内赋值**：

```cpp
Point(int x, int y) : x_(x), y_(y) { }   // 初始化
Point(int x, int y) { x_ = x; y_ = y; }  // 先默认构造，再赋值
```

对内置类型差别不大，但这三种成员**只能**用初始化列表：`const` 成员、引用成员、没有默认构造函数的类类型成员。

成员的真正初始化顺序由**声明顺序**决定，不是初始化列表里书写的顺序；两者不一致时容易出错（`-Wreorder` 会警告）。

##### 2. 析构函数

- `~类名()`，无参数、无返回值，不能重载，一个类只能有一个
- 自动调用时机：栈对象出作用域、`delete` 堆对象、临时对象所在表达式结束
- 职责：释放这个对象持有的资源

```cpp
~m_dynamic_arr(){ delete[] arr; }
```

- 构造里 `new` 配析构里 `delete`，`new[]` 配 `delete[]`，两者不能混用（`new[]` 配 `delete` 是未定义行为）
- 析构函数里不要抛异常

##### 3. 构造与析构的顺序

- 成员按**声明顺序**构造，按**完全相反的顺序**析构
- 基类先构造、派生类后构造；析构时反过来，派生类先析构、基类后析构

##### 4. RAII：把释放交给析构函数

```cpp
{
    m_dynamic_arr a(10, 0);   // 构造：申请内存
}                             // 出作用域：自动 delete[]，无需手动写
```

这也是为什么 `my_arr.delete_m_dynamic_arr();` 不该出现在 `main` 里——资源的释放责任属于对象自己，不属于调用者。

##### 5. 析构函数要 `delete`，就必须考虑拷贝

编译器默认生成的拷贝构造、拷贝赋值是**浅拷贝**，只复制指针本身：

```cpp
m_dynamic_arr b = a;   // b.arr 与 a.arr 指向同一块堆内存
                       // 两个对象析构时各 delete[] 一次 → double free
```

Rule of Three：析构函数、拷贝构造、拷贝赋值这三个只要需要其中一个，另外两个通常也要处理（拷贝的细节见 2.3）。三种做法：

1. 不允许拷贝 → `= delete`
2. 允许拷贝 → 自己写深拷贝
3. 用 `std::vector` / `std::unique_ptr` 做成员，交给标准库管

##### 6. 基类的析构函数要 `virtual`

```cpp
Base* p = new Derived();
delete p;   // 基类析构不是 virtual 时，Derived 的析构不会被调用 → 资源泄漏
```

只要这个类可能被继承、并可能通过基类指针删除，析构函数就必须声明为 `virtual`。


#### 2.3. 拷贝构造函数

一句话：**用一个“已存在的对象”去初始化一个“正在创建的新对象”时调用**。

```cpp
Student s1("张三", 18);   // 普通构造

Student s2 = s1;          // 拷贝构造
Student s3(s1);           // 拷贝构造，与上面完全等价
```

`Student s2 = s1;` 里虽然出现了 `=`，但 `s2` 是此刻正在创建的新对象，所以调的是**拷贝构造**，不是赋值运算符。判断标准只有一条：**左边是不是正在被创建**。

##### 1. 拷贝构造 vs 拷贝赋值

| 写法 | 调用的是 | 前提 |
| :--- | :--- | :--- |
| `Student s2 = s1;` | 拷贝构造 | `s2` 正在创建 |
| `Student s3(s1);` | 拷贝构造 | 同上，两种写法等价 |
| `s2 = s1;` | 拷贝赋值 `operator=` | `s2` 已经存在 |
| `void f(Student s); f(s1);` | 拷贝构造 | 形参按值传递 |
| `Student f(){ Student t; return t; }` | 拷贝构造（常被 RVO 省掉） | 按值返回 |

##### 2. 默认拷贝构造是浅拷贝

编译器隐式生成的拷贝构造是**逐个成员复制**：`int` 复制值，指针成员复制的是**地址**。而且隐式生成的拷贝构造是 `public` 的，不受类里 `private:` 区间影响——这正是单例必须显式 `= delete` 的原因。

##### 3. 两个典型坑

`age = new int(*other.age);` 读作：在堆上申请**一个 int**（大小由类型 `int` 决定，不用手写），用 `*other.age` 的**值**作为初值。圆括号里是初始值，方括号 `new int[n]` 里才是数量。

```cpp
// 坑一：自己写了拷贝构造，却漏了成员
Student(const Student &other){
    age = new int(*other.age);   // 只深拷贝了 age，name 没赋值
}                                // → s3.getName() 是空串
// 正确写法：: name(other.name), age(new int(*other.age))

// 坑二：持有 new 资源，却没写拷贝构造（本例里同结构的 Student1）
Student1 a("张三", 18);
Student1 b = a;   // 浅拷贝：a.age 与 b.age 指向同一块内存
                  // 两个对象析构时各 delete 一次 → double free
```

只要类里有 `new`（持有资源），就必须三选一：**写深拷贝**、**`= delete` 禁止拷贝**、**改用 `std::string` / `std::vector` / 智能指针做成员**。这就是 Rule of Three 的实际后果（见 2.2 第 5 条）。


#### 2.4. 单例模式（Singleton）

一句话：**全进程只允许存在一个对象，并由类自己提供一个统一的访问入口**。

为什么需要：配置、日志器、连接池、缓存、设备句柄这类资源客观上只能有一份，出现两份就会有“改了 A 那份、B 那份不知道”的问题。反过来，**能用参数传进去的依赖就不要用单例**——它本质是“有类型的全局变量”，隐式依赖、难做单元测试都是它的固有缺点。

##### 1. 四个必备要素

```cpp
class A {
    static A m_instance;      // ① 静态实例：只声明，不分配存储
    string m_name;

    A() {}                    // ② 私有构造：外部无法 A a; 也无法 new A
    A(const A &) = delete;    // ③ 禁止拷贝：无法复制出第二份
    ~A() {}                   // ④ 私有析构：外部无法 delete
public:
    static A &getInstance() { return m_instance; }   // 唯一入口，返回引用
};

A A::m_instance;              // 类外定义，全程序恰好一次（C++17 可用 inline static 省掉）
```

`= delete` 是“把函数标记为已删除”：它仍参与重载决议，一旦被选中就编译报错（`use of deleted function`）。加在拷贝构造上，`A b = a;`、按值传参、按值返回**全部编译不过**。

##### 2. 饿汉 vs 懒汉

| | 饿汉（Eager） | 懒汉（Lazy） |
| :--- | :--- | :--- |
| 创建时机 | `main` 之前，静态成员初始化时 | 第一次调用 `getInstance()` |
| 写法 | `static A instance;` + `return instance;` | `static A *p;` + `if (!p) p = new A();` |
| 线程安全 | 天然安全，无需加锁 | 检查与创建不是原子操作，需要自己处理 |
| 释放 | 程序结束自动析构 | `new` 出来的不 `delete` 就永远不析构 |
| 缺点 | 即使没用到也会构造；跨编译单元静态初始化顺序不确定 | 并发要处理、需要管理释放 |

##### 3. 懒汉的并发坑

```cpp
static A *getInstance() {
    if (m_instance == nullptr) {        // ← 两个线程可能同时判真
        static std::mutex mtx;
        std::lock_guard<std::mutex> lock(mtx);
        m_instance = new A();           // 各 new 一次，后一个覆盖前一个 → 前一块泄漏
    }
    return m_instance;
}
```

判断写在锁外，所以“检查 + 创建”不是原子的。修法是**锁内再检查一次**（双重检查）。

##### 5. 单例的常见错误

| 写法 | 结果 |
| :--- | :--- |
| `static A getInstance()` | 按值返回要拷贝 → 撞上被删除的拷贝构造，编译错误 |
| `A obj = A::getInstance();` | 按值接收同样要拷贝 → 编译错误 |
| 只写 `static A m_instance;` 不写类外定义 | 链接错误 `undefined reference` |
| 析构私有 + 用 `new` 创建 | 外部删不掉，进程结束析构也不跑 → 清理逻辑永远不执行 |
| 析构 `public` 时外部 `delete A::getInstance();` | 静态指针悬垂，下次拿到野指针 |
| 把静态成员定义写进 `main` | 编译错误，静态成员只能在命名空间作用域定义 |

判断口诀：**类里出现 `A` 的地方都必须是 `A&` 或 `A*`；一旦按值，就是复制，就会撞上 `= delete`。**


### **3. 内存管理**
#### 3.1. 进程的内存布局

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

#### 3.2. new / delete

`new` 不是“创建一个指针”，而是**在堆上创建对象，然后把它的地址返回**：

```cpp
A *p = new A();   // ① operator new(sizeof(A)) 申请空间
                  // ② 在这块内存上调用 A()  ← 这一步才让字节串变成“对象”
                  // ③ 返回对象地址
```

- 指针变量 `p` 自己还在栈上，堆上的是那个对象；`p` 只是存着它的地址。
- `delete p;` 是镜像的两步：先调析构函数 `~A()`，再归还内存。
- 对比 `malloc(sizeof(A))`：只申请空间、**不调用构造函数**，所以 `new` 配 `delete`、`malloc` 配 `free`，两套不能混。
- 括号有区别：`new int;` 未初始化、`new int();` 零初始化、`new int(5);` 初始化为 5。对自定义类无差别（都调用默认构造）。
- `new[]` 必须配 `delete[]`，配 `delete` 是未定义行为。

### **4. 系统编程**
#### 4.1. 非阻塞 I/O

把文件描述符设为非阻塞后，调用同样的 `read` / `recv` / `write`，如果数据没准备好（写方向是内核缓冲区已满），系统调用不会阻塞等待，而是立即返回 `-1`，并把 `errno` 置为 `EAGAIN` 或 `EWOULDBLOCK`（Linux 上两者是同一个值）。程序可以继续做别的事，通常配合 select/poll/epoll/kqueue 等多路复用使用。


### **5. 代码规范**
#### 5.1. 命名规范

看名字代表什么“身份”，不看长短：

| 身份 | 写法 | 例子 |
| :--- | :--- | :--- |
| 类 / struct / enum / using | 大驼峰 | `DynamicArr`、`SocketServer` |
| 函数 / 方法 | 大驼峰或小驼峰（跟项目走） | `DoSomething()` / `doSomething()` |
| 局部变量 / 参数 | 小驼峰或蛇形 | `itemCount` / `item_count` |
| 成员变量 | 加 `m_` 前缀或 `_` 后缀 | `m_count` / `count_` |
| 全局变量 | `g_` 前缀 | `g_config` |
| 常量 / constexpr | `k` + 大驼峰，或全大写 | `kMaxSize` / `MAX_SIZE` |
| 宏 | 全大写蛇形（无例外） | `MAX_BUFFER_SIZE` |
| 命名空间 | 全小写 | `my_project` |

- 前缀只表达作用域，不表达类型：`m_` 成员、`g_` 全局、`s_` 静态、`k` 常量。
- 一个名字只能用一种风格，`get_UserName` 这种混写的比用错风格更难读。
- 同一项目里选定一套就别换：Google 风格是类 `MyClass`、函数 `DoSomething()`、变量 `item_count`、成员 `count_`、常量 `kMaxSize`；很多教学/引擎代码则是函数 `doSomething()`、成员 `m_count`、常量 `MAX_SIZE`。
- 类名不要带 `m_`，那是成员变量的前缀，`m_dynamic_arr` 这种类名会被误读成成员。


## 综合练习
### **1. TCP 的 recv 返回值**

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
