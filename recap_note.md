## 使用约定

> 维护这份笔记前先读本节，按同一套格式继续写。

<details>
<summary>点击展开</summary>

### 文件与目录

- 笔记本体：`recap_note.md`，这是唯一入口。
- 图片：`pics/`，全部用 SVG。
- 示例代码：`Learning_files/NN-主题/`，目录编号与笔记分类不必一一对应，引用时用相对路径。
- 笔记里只放结论和最小示例，完整可运行代码留在 `Learning_files` 里。

### 文档结构

- 两大部分：`## 综合笔记`（知识点）、`## 综合练习`（题目与实践），序号**各自独立**从 1 开始。
- 三级分类：`### **N. 分类名**`，如 `### **2. 类与对象**`。
- 四级小节：`#### N.M. 小节名`，如 `#### 2.3. 拷贝构造函数`，编号在分类内连续。
- 更细的分点：`#####` 加简短标题，如 `##### 声明语法`。
- 未编号的分类（如「注释写法」）不占用 0–5 的序号，保持现状即可。

### 掌握程度标记

标题末尾用彩色圆点 + 文字标注掌握程度，**只用 emoji，不要用 `<span style>` 着色**——大纲显示的是标题原文，标签会原样露出来。

| 标记 | 含义 | 判断标准 | 正文处理 |
| :--- | :--- | :--- | :--- |
| 🟢 已掌握 | 能独立讲清楚，能写出可用代码 | 不翻笔记就能写对 | 折叠进 `<details>`，不删除 |
| 🟡 持续关注 | 看得懂，但细节会忘、容易用错 | 需要翻笔记才能写对 | 不折叠，正常显示 |
| 🔴 基本不会 | 目前还写不出来 | 讲不清原理，也写不出代码 | 不折叠，正常显示，优先复习 |

核心规则：**越不熟的越显眼**——只有 🟢 折叠，🟡 和 🔴 都保持展开。

`📝 待练习` 是另一个维度：`Learning_files` 里没有对应练习代码，或代码没覆盖该节核心点的小节，在标题末尾追加这个标记；补完练习后删掉。它和掌握程度可以同时出现，例如 `（🟢 已掌握 · 📝 待练习）`。

```markdown
#### N.M. 小节名（🟢 已掌握）

<details>
<summary>点击展开</summary>

正文……

</details>

#### N.M. 小节名（🔴 基本不会）

正文直接写，不折叠。
```

- 标题必须留在 `<details>` **外面**，否则大纲里看不到这一节。
- 一个 `<details>` 只包一个小节，`<summary>` 固定写「点击展开」。
- 标记只反映**当前**状态。复习后按 🔴 → 🟡 → 🟢 升级：改标题里的标记，同时把正文折叠或展开。

### 图片

- 统一放 `pics/`，用 SVG（矢量、体积小、缩放不失真）。
- 引用写法：`![一句话说明](pics/文件名.svg)`。
- 配色固定：底色 `#F7F7F8`、主绿 `#0FDC78`、浅绿 `#E5FFF2`、深绿 `#004D26`、正文 `#171717`、次要文字 `#52525B`。
- 必须带 `@media (prefers-color-scheme: dark)` 覆盖，保证深色模式可读。
- 画布宽按 720 设计，字号 11–14px，中文标签尽量短。
- 文字样式写成 `font-size` / `font-family` 属性，不要只依赖 `<style>` 里的 `font:` 简写，否则部分渲染器会丢失字号。
- 改完验一遍 XML：`python3 -c "import xml.etree.ElementTree as ET; ET.parse('pics/x.svg')"`。

### 文风

- 每个小节第一句先给结论，再展开表格、代码、要点。
- 易错点标「坑」，必须背的结论标「死记」。
- 代码块都标语言，示例尽量能直接编译。
- 交叉引用写小节号（如「详见 1.2」），不写页码。
- 每个知识点末尾标注对应源码，格式固定为「示例代码见 [文件名](Learning_files/目录/文件.cpp)」：链接文字只写文件名，不写完整路径；多个文件用顿号分隔。

### 修改纪律

- **不删**已折叠的 🟢 内容，只允许修正错误。
- **不重排**已有编号；新增小节接在该分类末尾（如 2.6）。
- 新开分类用下一个序号；分类名定下后就别改。
- 未编号分类「疑问与补充」固定放在「综合笔记」最前，新条目放最上面。

### 内容流向

判断一条内容放哪儿，只看两件事：属于已有知识点还是全新的、现在熟不熟。

| 情况 | 处理 |
| :--- | :--- |
| 全新的知识点 | 直接写成正式小节，编号接在所属分类末尾 |
| 整块缺失、但还没梳理清楚的知识点 | 先记入「疑问与补充」当待补清单，补完后升成正式小节 |
| 已有知识点上的边界、例外、琐碎细节 | 记入「疑问与补充」，只写问题 + 结论 + 详见 |
| 疑问与补充里的条目掌握了 | 结论并入原小节正文，条目移出（毕业） |
| 已掌握的小节又变陌生 | 抽回「疑问与补充」当新条目（回炉），同时把原小节标记降为 🟡 并展开 |

回炉时标记必须同步改：一边显示 🟢 折叠、一边挂着「又忘了」，笔记就自相矛盾了。

</details>

---

## 综合笔记
### 疑问与补充

记录已掌握知识点上冒出的新问题。只写三样：问题、结论、详见哪个小节；正文细节仍归原小节，这里不重复。平时最新一条放最上面，整批补录的待补清单按课程顺序排。

```markdown
#### 一句话描述问题

**结论**：一句话给答案。

**详见**：2.5

**坑/代码**（可选）：能复现问题的最小例子。
```

#### `inline` 到底在解决什么问题？

**结论**：`inline` 不只是「让函数展开」的建议，更关键的是**允许同一个函数 / 变量在多个 `.cpp` 里各有一份定义，链接时不报重复定义**。

**为什么需要它**：

```cpp
// util.h
int max(int a, int b) { return a > b ? a : b; }   // 普通函数写在头文件里
```

`a.cpp` 和 `b.cpp` 都 `#include "util.h"`，链接时就有两份 `max` 定义 → `multiple definition`。

加上 `inline` 就允许这种「每个编译单元各有一份」的写法，链接器最后只保留一份：

```cpp
// util.h
inline int max(int a, int b) { return a > b ? a : b; }
```

**三个常见用法**：

1. 头文件里的小函数：加 `inline`，避免重复定义。
2. 类内直接定义的成员函数：**默认就是 inline**，不用自己写。
   ```cpp
   class A {
   public:
       int get() const { return x_; }   // 隐式 inline
   private:
       int x_ = 0;
   };
   ```
3. C++17 的 inline 变量：头文件里定义全局变量 / 静态成员也不重复。
   ```cpp
   inline int g_count = 0;                     // 头文件里可以放心写
   class A { inline static int count_ = 0; };  // 不用再写类外定义
   ```

**容易误解的点**：

- `inline` 只是**建议**，编译器可以选择不展开；`-O0` 下通常就不展开。取函数地址时也必须有真实的函数体。
- 类内成员函数、`constexpr` 函数默认带 inline 属性。
- `inline` 函数的**定义**必须在每个使用它的编译单元里可见，所以一般放头文件；只在头文件写声明、在某个 `.cpp` 写定义，链接会找不到。
- 各个编译单元里的 inline 定义必须**完全一致**，否则是未定义行为。
- `static inline` 和 `inline` 不一样：`static` 是内部链接，每个编译单元各有一份自己的副本；`inline` 是外部链接，最后合并成一份。

**详见**：1.5 static & const、1.6 头文件包含。

#### `std::cout` 和 `std::ostream` 是什么关系？

**结论**：`std::ostream` 是**类**（类型），`std::cout` 是它的一个**全局对象**。

```cpp
std::ostream& print(std::ostream& os) {   // 参数类型是类
    os << "hello";
    return os;
}

print(std::cout);   // 传入的是对象
```

- `std::cin` 是 `std::istream` 的对象；`std::cerr`、`std::clog` 也都是 `std::ostream` 的对象。
- `std::cout` 在 `<iostream>` 里定义，全局只有一个，程序启动时构造、`main` 返回后析构。
- `operator<<` 能写成全局函数，就是因为第一个参数是 `std::ostream&`，`std::cout` 作为实参传进去。
- 不能直接 `std::ostream os;`——流对象要绑定具体的缓冲区，标准库不允许随便造一个。

**详见**：1.7 输入输出机制。

#### 构造函数初始化列表 `a(x)` 里谁是成员、谁是形参？

**问题**：`Foo(int x, int y) : a(x), b(y) {}` 冒号后面，圆括号左边和右边分别是什么？

**结论**：冒号开始初始化列表，每一项都写成 `成员(初值)`：**括号左边永远是成员变量，括号右边是给它的初值**，这里分别是形参 `x`、`y`。

```cpp
class Foo {
    int a;
    int b;
public:
    // 读作：用形参 x 初始化成员 a，用形参 y 初始化成员 b
    Foo(int x, int y) : a(x), b(y) {}
};
```

- 记忆：**左边是「谁」，右边是「用什么」**；`a(x)` 就是把 `x` 的值交给成员 `a`。
- 初始化顺序看**成员的声明顺序**（先 `a` 后 `b`），不是初始化列表里写的顺序。
- 这三种成员只能用初始化列表：`const` 成员、引用成员、没有默认构造函数的类类型成员。
- 它不是赋值：`a = x;` 写在函数体里是「先默认构造再赋值」，对上面三类成员直接编译不过。

**详见**：2.2 构造函数。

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

### **0. 环境与工具**
- **plugin: ScriptKit, make&shell, clangd, CodeLLDB**

#### 0.1. ScriptKit（🟢 已掌握）

<details>
<summary>点击展开</summary>

1. ScriptKit 使用Makefile内的target快捷键进行编译和调试，任务名的head char必须是字母或下划线

```cpp
^[a-zA-Z_][0-9a-zA-Z_]*$ // 正则规则
```

</details>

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


#### 0.3. 编译流程与常用 g++ 参数（🟢 已掌握）

<details>
<summary>点击展开</summary>

一句话：`g++ main.cpp -o main` 一条命令，背后是「预处理 → 编译 → 汇编 → 链接」四步。

| 阶段 | 做什么 | 只走到这一步 |
| :--- | :--- | :--- |
| 预处理 | 展开 `#include`、替换宏、删注释、处理条件编译 | `g++ -E main.cpp -o main.i` |
| 编译 | C++ 源码 → 汇编代码 | `g++ -S main.cpp -o main.s` |
| 汇编 | 汇编代码 → 机器码目标文件 | `g++ -c main.cpp -o main.o` |
| 链接 | 合并多个 `.o` 和库，生成可执行文件 | `g++ main.o -o main` |

三种编译方式：

- 一步到位：`g++ main.cpp -o main`
- 分步编译：每个 `.cpp` 先 `-c` 成 `.o`，再统一链接；改哪个文件只重编哪个
- 交给 Makefile / IDE 任务（本笔记 0.1 / 0.2 的 ScriptKit 配置）

常用参数：

| 参数 | 作用 |
| :--- | :--- |
| `-o 文件名` | 指定输出文件名，不写默认 `a.out` |
| `-c` | 只编译成 `.o`，不链接 |
| `-g` | 带调试信息，gdb / lldb 需要 |
| `-Wall -Wextra` | 打开常用警告 |
| `-O0` / `-O2` | 优化级别，调试用 `-O0` |
| `-std=c++17` | 指定语言标准 |
| `-I 目录` | 追加头文件搜索目录 |
| `-L 目录` / `-l 库名` | 追加库搜索目录 / 链接库 |
| `-fsanitize=address` | 检测越界、double free、use-after-free |

坑：`-c` 和 `-o` 一起用时，`-o` 指的是 `.o` 文件；多文件程序不能只编译 `main.cpp`，否则链接时缺符号。

参考：老师《第一天 2-环境搭建与程序运行》。

示例代码见 [helloworld.cpp](Learning_files/01-basics/helloworld.cpp)。

</details>


### **1. C++ 基础**

#### 1.1. namespace（🟢 已掌握）

<details>
<summary>点击展开</summary>

namespace 常写进头文件，用来避免命名冲突；但头文件里只放声明，变量 / 函数定义放 `.cpp`，否则多个 `.cpp` 一包含就重复定义（C++17 可用 `inline` 变量）。`using namespace std;` 一般只放在 `.cpp` 或 `main` 里，不要写进头文件。

```cpp
namespace student {          // 头文件里只放声明，定义放 .cpp
    extern int id;
    void init();
}

namespace school {
namespace student {          // 嵌套：school::student
    extern std::string name;
}
}

using namespace std;         // 只放在实现文件里，别写进头文件
```

示例代码见 [namespace_intro.cpp](Learning_files/01-basics/namespace_intro.cpp)、[namespace_exer.hpp](Learning_files/01-basics/namespace_exer.hpp)。

</details>

#### 1.2. 引用传递 & 引用返回（🟢 已掌握）

<details>
<summary>点击展开</summary>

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

- 想通过返回值改原对象，必须用引用接：`int& x = get_value(v);`；用 `int x = ...` 接只会得到一份拷贝。
- 返回引用的安全前提：**被引用的对象必须活得比引用久**。
  - 安全：返回 `static` 对象、全局对象、引用参数本身、`*this`
  - 危险：返回局部变量的引用 → 悬垂引用（未定义行为，`-Wreturn-local-addr`）

##### 对应练习

```cpp
void edit_value(int& value) { value = 100; }   // 引用传参：改的是原变量
int& get_value(int& value) { return value; }   // 引用返回：返回原变量本身

int a = 10;
edit_value(a);              // a 变成 100

int arr[10] = {0};
get_value(arr[0]) = 1000;   // 返回引用，可以直接当左值赋值
```

示例代码见 [Rt_test.cpp](Learning_files/03-reference_type/Rt_test.cpp)。

</details>

#### 1.3. 缺省参数（🟢 已掌握）

<details>
<summary>点击展开</summary>

使用缺省的函数时，尽量把右边的值赋好，调用时从左向右赋值。

```cpp
int add1(int a, int b)         { return a + b; }
int add2(int a, int b = 0)     { return a + b; }
int add3(int a = 0, int b = 0) { return a + b; }

add1(1, 2);   // 两个都传
add2(2);      // b 用默认值 0
add3();       // 两个都用默认值
```

示例代码见 [default_p_test.cpp](Learning_files/04-default_parameter/default_p_test.cpp)。

</details>

#### 1.4. 函数重载（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

只要它们的参数列表不同即可，判定规则：
- 参数个数不同
- 参数类型不同
- 参数顺序不同

</details>

#### 1.5. static & const

两个维度互相独立、可以叠加：`static` 决定**这份数据归谁**，`const` 决定**能不能改**。

##### static 在三个位置上的含义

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

##### const 的三层含义

- 修饰**数据成员**：这份值出生后不可改。非静态 `const` 成员**必须**初始化（声明处给默认值，或写进初始化列表），**不能**在构造函数体里赋值。
- 修饰**成员函数**（尾部 `const`，如 `bool is_valid() const;`）：表示这个函数不修改对象，和 `const` 数据成员无关。只有常成员函数才能被 `const` 对象 / `const` 引用调用。
- 修饰**引用 / 参数**（`const A&`）：只读别名，不复制、也不能通过它改原对象（详见 1.2）。

##### 【死记】初始化与定义的硬性规则

|  | 非 `const` | `const` |
| :--- | :--- | :--- |
| **非 `static`**（每个对象一份） | 声明处给默认值，或构造函数初始化列表 | **必须**初始化：声明处默认值 或 初始化列表；**不能**在构造函数体里赋值 |
| **`static`**（全类一份） | 类外定义一次，或 `inline static` | 同上，走 `static` 规则，`inline static const int k = 128;` 一行搞定 |

- 「要么类外定义、要么 `inline`」**只针对数据成员**；静态成员函数在类内直接写就行，不用补任何定义。
- 真正导致 `undefined reference` 的是「只声明、既没有初值也没有类外定义」：`static const int k;` 单独写能编译，但一旦 odr-use（取地址、绑定引用等）就会链接错误；`static const int k = 128;` 在不取地址时常常能过。

##### 对应练习

```cpp
class A { public: static int a; };
int A::a = 100;              // 类内声明，类外定义一次

int& num() {
    static int b = 1000;     // 函数内 static：只初始化一次
    return b;
}

class Dish {
    const std::string m_name;   // const 成员：只能走初始化列表
    const int m_price;
public:
    Dish(std::string name, int price) : m_name(name), m_price(price) {}
    std::string printName() const { return m_name; }   // 常成员函数
};
```

示例代码见 [static_introduction.cpp](Learning_files/10-static/static_introduction.cpp)、[const_review.cpp](Learning_files/14-const_review/const_review.cpp)。


#### 1.6. 头文件包含与头文件保护（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

一句话：`<>` 找系统和标准库，`"..."` 先找当前目录；一个头文件只能被展开一次。

**三种包含方式**（C 标准库逐步迁移到 C++）：

| 写法 | 说明 |
| :--- | :--- |
| `#include <stdio.h>` | C 风格，`printf` 等直接进全局命名空间，容易重名 |
| `#include <cstdio>` | C 库的 C++ 写法，函数放进 `std::`，推荐 |
| `#include <iostream>` | C++ 专属标准库，无 `.h` 后缀 |

- `#include "my.h"`：先搜当前源文件目录，再搜系统目录，用于自己写的头文件。
- `#include <vector>`：只搜系统 / 标准库目录。

**头文件里放什么**：函数声明、类定义、常量、`inline` 函数、模板；**不放**普通函数实现、全局变量定义、`main`。否则多个 `.cpp` 一包含就重复定义（`multiple definition`）。

**头文件保护**，防止同一个头文件被重复展开：

```cpp
// 写法一：include guard，所有编译器都支持
#ifndef NETWORK_SERVER_HPP
#define NETWORK_SERVER_HPP

void init();       // 只放声明

#endif
```

```cpp
// 写法二：现代写法，多数编译器支持
#pragma once

void f();
```

**C / C++ 混编**：C++ 会对函数名做名称修饰，C 不会。包含 C 头文件时用 `extern "C"` 关掉修饰：

```cpp
extern "C" {
#include <sys/socket.h>   // 你的 namespace_exer.hpp 就是这么包的
}
```

更稳妥的写法是在 C 头文件内部自己判断：

```cpp
#ifdef __cplusplus
extern "C" {
#endif

void c_function(void);

#ifdef __cplusplus
}
#endif
```

参考：老师《第一天 3-头文件包含》。

示例代码见 [namespace_exer.hpp](Learning_files/01-basics/namespace_exer.hpp)。

</details>


#### 1.7. 输入输出机制（iostream）（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

一句话：C++ 把输入输出抽象成「流」，`<<` / `>>` 是重载后的运算符。

| 流对象 | 方向 | 缓冲 | 用途 |
| :--- | :--- | :--- | :--- |
| `std::cin` | 输入 | 带缓冲 | 从键盘读数据 |
| `std::cout` | 输出 | 通常行缓冲 | 普通输出 |
| `std::cerr` | 输出 | 无缓冲（立即输出） | 错误信息，程序崩溃也能看到 |
| `std::clog` | 输出 | 带缓冲 | 日志 |

**`<<` / `>>` 为什么能用**：它们本来是左移 / 右移运算符，标准库为流对象重载了它们：

```cpp
std::cout << "hello";     // 等价于 operator<<(std::cout, "hello")
std::cin >> age;          // 等价于 operator>>(std::cin, age)
```

重载后的运算符返回流对象自身的引用，所以可以链式写：

```cpp
std::cout << "age = " << age << '\n';
std::cin >> width >> height;
```

- `std::endl` 等于 `'\n'` 再加一次刷新缓冲区；频繁输出时用 `'\n'` 更快。
- `cin >> x` 返回 `cin` 本身，可以放进条件里判断读取是否成功：`while (std::cin >> x) { ... }`。
- 读取失败后要 `std::cin.clear()` 清状态，再用 `ignore()` 丢掉缓冲区里的坏字符。

##### 对应练习

```cpp
int a = 10;
std::cout << a << std::endl;   // 没有占位符，直接输出变量的值
std::cin >> a;                 // 从键盘读回 a
std::cout << a << std::endl;
```

示例代码见 [cin_cout_feature.cpp](Learning_files/01-basics/cin_cout_feature.cpp)。

参考：老师《第一天 5-输入输出机制》。

</details>


#### 1.8. std::string 常用操作（🟢 已掌握）

<details>
<summary>点击展开</summary>

一句话：`std::string` 是自带长度、自动管理内存的字符串，不再需要手写 `char*` 和 `'\0'`。

```cpp
#include <string>

std::string s = "hello";
std::string t("world");
```

| 操作 | 写法 | 说明 |
| :--- | :--- | :--- |
| 长度 | `s.size()` / `s.length()` | 两者等价，不含结尾 `'\0'` |
| 下标 | `s[0]` / `s.at(0)` | `at` 越界会抛异常，`[]` 不检查 |
| 拼接 | `s + t` / `s.append(t)` / `s += t` | `+` 返回新字符串 |
| 比较 | `s == t`、`s < t` | 按字典序 |
| 查找 | `s.find("ll")` | 返回下标，找不到返回 `std::string::npos` |
| 截取 | `s.substr(pos, len)` | 从 `pos` 开始取 `len` 个字符 |
| 转 C 字符串 | `s.c_str()` | 返回 `const char*`，用于 C 接口 |
| 数字转字符串 | `std::to_string(42)` | 支持 int / double 等 |
| 字符串转数字 | `std::stoi(s)` / `std::stod(s)` | 失败会抛异常 |

```cpp
std::string s = "hello world";

if (s.find("world") != std::string::npos) {
    // 找到了
}

const char* c = s.c_str();   // 只读，不要 delete
printf("%s\n", c);
```

坑：

- `c_str()` 返回的指针指向 `string` 内部，字符串一修改就可能失效，不能长期保存。
- `find` 返回的是 `size_t`，不要用 `int` 接；判断失败用 `!= std::string::npos`，不要和 `-1` 比。
- `s[100]` 越界是未定义行为，需要检查时用 `at()`。

##### 对应练习

```cpp
std::string str1 = "hello world!";
std::string str2 = "nihao";

std::string str3 = str1 + str2;          // 拼接
std::cout << str3.length() << '\n';      // 长度
std::cout << str1.compare(str2) << '\n'; // 比较
```

你目前练过的是拼接、比较、长度；`find`、`c_str`、`to_string` 还没写，回头补到 `string_test.cpp`。

示例代码见 [string_test.cpp](Learning_files/05-string/string_test.cpp)。

参考：老师《第二天 3-字符串 string》。

</details>


#### 1.9. 命名空间进阶（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

一句话：命名空间既能分层，也能把名字锁在当前文件里。

**嵌套命名空间**：

```cpp
namespace school {
namespace student {
    std::string name;
    int age;
}
}

// C++17 可以写成
namespace school::student {
    int id;
}
```

访问要逐层写：`school::student::name`。

**匿名命名空间**：没有名字，成员只在当前 `.cpp` 可见，效果类似给全局变量 / 函数加 `static`：

```cpp
namespace {
    std::string msg;   // 别的文件链接不到
    int code;
}
```

C++ 里优先用匿名命名空间，`static` 更多是 C 的遗留写法。

**同名命名空间自动合并**：多个文件里写同一个 `namespace`，编译器会把它们并成一个，所以大型项目可以按文件拆开实现。

**using 声明 vs using 指示**：

| 写法 | 作用 | 建议 |
| :--- | :--- | :--- |
| `using std::cout;` | 只引入一个名字 | 头文件 / 局部作用域可用 |
| `using namespace std;` | 引入整个命名空间 | 只放在 `.cpp` 或 `main` 里，别进头文件 |

```cpp
using std::cout;      // 只把 cout 拿出来
cout << "hi\n";

using namespace std;  // 整个 std 都可见，容易和自定义名字撞车
```

`::name` 表示全局作用域，`std::name` 表示标准库；两者冲突时用前缀写清楚。

示例代码见 [namespace_intro.cpp](Learning_files/01-basics/namespace_intro.cpp)。

参考：老师《第一天 4-命名空间》。

</details>


#### 1.10. 缺省参数的硬规则（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

一句话：默认值只能从右往左给，而且只能给一次。

```cpp
void f(int a, int b = 10, int c = 20);   // 正确
// void f(int a = 1, int b, int c);      // 错误：左边给了，右边没给
```

四条硬规则：

1. **从右往左**：某个参数有默认值，它右边的所有参数都必须有默认值。
2. **只能指定一次**：默认值只能出现在声明或定义其中一处，两边都写会编译错误。
3. **声明与定义分离时写在声明里**：调用方只看得到声明，默认值必须让调用方看见。
4. **声明和定义的参数个数、类型、顺序要一致**；参数名可以不同，默认值只写在声明处。

```cpp
// my.h
void f(int a, int b = 10);   // 默认值写这里

// my.cpp
void f(int a, int b) { ... } // 这里不能再写 = 10
```

坑：默认参数和重载可能撞车：

```cpp
void g(int a);
void g(int a, int b = 0);

g(1);   // 两个都能匹配，二义性，编译错误
```

参考：老师《第二天 2-缺省参数》。

示例代码见 [default_p_test.cpp](Learning_files/04-default_parameter/default_p_test.cpp)。你代码里的 `add2(int a, int b = 0)` 是第 1 条，`add3(int a = 0, int b = 0)` 是右边全部给默认值的情况。

</details>


#### 1.11. 函数重载决议（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

一句话：重载只看参数列表，返回值不参与；能精确匹配就不做转换。

判定之外的三条补充：

- **返回值类型不参与重载**：`int f(int)` 和 `double f(int)` 不能共存。
- **顶层 const 不区分**：`void f(int)` 与 `void f(const int)` 是同一个函数。
- **数组 / 函数会退化**：`void f(int[])` 等价于 `void f(int*)`。

**名称修饰（name mangling）**：编译器把参数类型编进函数名，链接器才能区分同名函数；`extern "C"` 会关掉修饰，所以 C 函数不能重载。

**重载决议顺序**（从好到差）：

1. 精确匹配：`int` 参数选 `f(int)`
2. 类型提升：`char` → `int`、`float` → `double`
3. 标准转换：`int` → `double`（可能丢精度）
4. 用户定义转换：通过构造函数 / 转换运算符
5. 可变参数 `...`（最差）

```cpp
void func(int);
void func(double);

char c = 'a';
func(c);        // 提升成 int，选 func(int)
float f = 1.5f;
func(f);        // 提升成 double，选 func(double)
func(3.14);     // 精确匹配 double
func(1);        // 精确匹配 int
```

如果两个版本一样好，编译器报「二义性」（ambiguous），不会自己猜。

**const 成员函数也能构成重载**：`f()` 和 `f() const` 按对象是否是 const 来选。

参考：老师《第二天 4-函数重载》。

</details>


### **2. 类与对象**
#### 2.1. 类的成员访问权限（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

类内成员的默认访问权限由定义时用的关键字决定：`class` 默认是 `private`，`struct` 默认是 `public`。默认私有和显式私有的成员在类外都不能直接访问，只能通过类提供的 `public` 成员函数。

| 对比项 | `public` | `protected` | `private` |
| :--- | :--- | :--- | :--- |
| 谁能访问 | 任何代码（类外、类内、派生类都可） | 本类和派生类的成员函数（友元也可） | 只有本类的成员函数和友元 |
| 对外接口 | 是类的对外接口 | 否，主要给派生类用 | 否，是内部实现细节 |
| 派生类 | 派生类可以直接访问 | 派生类可以直接访问 | 派生类不能直接访问，只能通过基类的 `public` / `protected` 接口 |

```cpp
class Base {
public:    int a = 10;   // 类外、派生类都能访问
protected:  int b = 20;   // 只有本类和派生类能访问
private:    int c = 30;   // 只有 Base 自己（和友元）能访问
};

class DerivedPub : public Base {
    void show() {
        std::cout << a << b << '\n';   // a、b 都能用；c 不可见
    }
};
```

示例代码见 [derived_class.cpp](Learning_files/15-derived_class/derived_class.cpp)。

</details>

#### 2.2. 构造函数和析构函数（🟢 已掌握）

<details>
<summary>点击展开</summary>

构造函数管对象的“出生”，析构函数管对象的“死亡”，两者配对负责一个对象占用的资源。

##### 1. 构造函数

- 名字与类名相同，没有返回类型（连 `void` 都不写）
- 创建对象时由编译器自动调用，不能手动调用
- 可以重载（参数列表不同）
- 一旦自己写了带参构造，编译器就不再自动生成默认构造函数

```cpp
class DynamicArr {
    int* arr;
    int m_capacity;
    int m_init_val;
public:
    DynamicArr(int capacity, int init_val)
        : m_capacity(capacity), m_init_val(init_val) {
        arr = new int[capacity];   // 构造里申请资源
    }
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
~DynamicArr(){ delete[] arr; }
```

- 构造里 `new` 配析构里 `delete`，`new[]` 配 `delete[]`，两者不能混用（`new[]` 配 `delete` 是未定义行为）
- 析构函数里不要抛异常

##### 3. 构造与析构的顺序

- 成员按**声明顺序**构造，按**完全相反的顺序**析构
- 基类先构造、派生类后构造；析构时反过来，派生类先析构、基类后析构

##### 4. RAII：把释放交给析构函数

```cpp
int main() {
    {
        DynamicArr a(10, 0);   // 构造：new int[10]
        LcdDevice lcd;         // 构造：open + mmap
    }                          // 出作用域：自动 delete[] / munmap + close
}
```

这也是为什么释放内存不该写成一个 `delete_xxx()` 让 `main` 手动调用——资源的释放责任属于对象自己，不属于调用者。

##### 5. 析构函数要 `delete`，就必须考虑拷贝

编译器默认生成的拷贝构造、拷贝赋值是**浅拷贝**，只复制指针本身：

```cpp
DynamicArr b = a;   // b.arr 与 a.arr 指向同一块堆内存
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

示例代码见 [construction&destruction_function.cpp](Learning_files/08-construction&destruction_function/construction&destruction_function.cpp)、[mem_management.cpp](Learning_files/09-mem_manage/mem_management.cpp)。

</details>


#### 2.3. 拷贝构造函数（🟢 已掌握）

<details>
<summary>点击展开</summary>

一句话：**用一个“已存在的对象”去初始化一个“正在创建的新对象”时调用**。

```cpp
int main() {
    Student s1("张三", 18);   // 普通构造

    Student s2 = s1;          // 拷贝构造
    Student s3(s1);           // 拷贝构造，与上面完全等价
}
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

示例代码见 [copy_constructor_test.cpp](Learning_files/12-copy_constructor/copy_constructor_test.cpp)。你的拷贝构造只深拷贝了 `age`、漏了 `name`，正好对应上面的坑一。

</details>


#### 2.4. 单例模式（Singleton）（🟢 已掌握）

<details>
<summary>点击展开</summary>

一句话：**全进程只允许存在一个对象，并由类自己提供一个统一的访问入口**。

为什么需要：配置、日志器、连接池、缓存、设备句柄这类资源客观上只能有一份，出现两份就会有“改了 A 那份、B 那份不知道”的问题。反过来，**能用参数传进去的依赖就不要用单例**——它本质是“有类型的全局变量”，隐式依赖、难做单元测试都是它的固有缺点。

##### 1. 四个必备要素

```cpp
class A {
    static A m_instance;      // ① 静态实例：只声明，不分配存储
    string m_name;

    A() {}                    // ② 私有构造：外部无法 A a; 也无法 new A
    A(const A &) = delete;    // ③ 禁止拷贝
    A& operator=(const A &) = delete;   //    赋值也禁掉，防止 a = b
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

判断写在锁外，所以“检查 + 创建”不是原子的。单纯在锁内再检查一次也不够：`m_instance` 是普通指针，锁外那次读仍然是数据竞争。C++11 起的稳妥写法是**函数内静态对象**（Meyers 单例），语言保证只初始化一次；或者用 `std::atomic<A*>` 配 acquire / release。

##### 4. 单例的常见错误

| 写法 | 结果 |
| :--- | :--- |
| `static A getInstance()` | 按值返回要拷贝 → 撞上被删除的拷贝构造，编译错误 |
| `A obj = A::getInstance();` | 按值接收同样要拷贝 → 编译错误 |
| 只写 `static A m_instance;` 不写类外定义 | 链接错误 `undefined reference` |
| 析构私有 + 用 `new` 创建 | 外部删不掉，进程结束析构也不跑 → 清理逻辑永远不执行 |
| 析构 `public` 时外部 `delete &A::getInstance();` | 静态对象被删掉，之后再访问就是悬垂引用 |
| 把静态成员定义写进 `main` | 编译错误，静态成员只能在命名空间作用域定义 |

判断口诀：**类里出现 `A` 的地方都必须是 `A&` 或 `A*`；一旦按值，就是复制，就会撞上 `= delete`。**

示例代码见 [Eager initialization.cpp](Learning_files/11-singleton_pattern/Eager%20initialization.cpp)、[Lazy initialization.cpp](Learning_files/11-singleton_pattern/Lazy%20initialization.cpp)、[singleton_test.cpp](Learning_files/11-singleton_pattern/singleton_test.cpp)。

注意：你的 Eager / Lazy 版把 `~Data()` 写成了 public，和上面第 ④ 条不一致；外部 `delete &Data::getInstance()` 会删掉静态对象。建议把析构改成 private。

</details>


#### 2.5. 继承与访问权限（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

访问控制是**两套独立机制**，混在一起才觉得绕：

| | 写在哪儿 | 回答什么问题 |
| :--- | :--- | :--- |
| 类内修饰 | 类体里的 `public:` / `protected:` / `private:` | 这个成员**谁能访问**（定“出身”） |
| 继承修饰 | 继承列表的 `public Base` / `protected Base` / `private Base` | 继承来的成员在子类里**变成什么权限**（定“续传”） |

![访问权限的可见范围](pics/access_modifier_scope.svg)

**图一：权限就是可见范围。** 最内圈＝本类成员函数，中间环＝派生类成员函数，最外环＝类外代码。彩色覆盖到第几层，就是哪些位置能访问它。

- `private` 只到最内圈
- `protected` 到中间环
- `public` 三层全包

![继承修饰后的权限](pics/inheritance_permission_matrix.svg)

**图二：继承只能收紧，不能放宽。** 规则是 `min(继承方式, 成员原权限)`：每行从左往右颜色只会变浅，永远不会变深。

| 基类成员原本 | `public` 继承 | `protected` 继承 | `private` 继承 |
| :--- | :--- | :--- | :--- |
| `public` | `public` | `protected` | `private` |
| `protected` | `protected` | `protected` | `private` |
| `private` | 不可访问 | 不可访问 | 不可访问 |

> **继承修饰不修改基类的成员权限**——`Base` 里的 `a` 仍是 `public`，只是 `D` 这个视角看到的是 `private`。同一个成员，父类与子类看到的权限可以不同。

两个必记点：

- **`private` 成员与继承方式无关**，任何方式都不可直接访问——它已经在最内圈，没有更靠内的位置可推。
- `private` 继承会让基类的 `public` 成员在子类里也变 `private`，外部通过子类对象也访问不到，所以 `private` 继承通常该改用**成员对象组合**。

**判断能不能访问，走两步**：

1. 查矩阵，得出这个成员**在子类里的权限**；
2. 回圆图，看**当前代码站在哪一圈**，够不够得着。

例子：`class DerivedProt : protected Base` 里的 `a`（基类 `public`）→ 矩阵给出 `protected` → 圆图里 `protected` 只到中间环，而 `main` 在最外环 → 访问失败。

默认规则：`class` 默认 `private` 成员 + `private` 继承；`struct` 默认 `public` 成员 + `public` 继承。

示例代码见 [derived_class.cpp](Learning_files/15-derived_class/derived_class.cpp)。

</details>


#### 2.6. 类与对象的基本模型（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

一句话：类是模板，对象才是真正占内存的实例；成员函数全类共用，不进对象。

```cpp
class Student {
public:
    void show() const;              // 成员函数：代码只有一份，所有对象共用
    void setAge(int age) { age_ = age; }
private:
    int age_;                       // 非静态数据成员：每个对象各有一份
    static int count_;              // 静态成员：属于类，所有对象共用
};
```

- 类定义本身不产生对象，也不分配对象的内存；`Student s;` 时才分配。
- 对象里放的是**非静态数据成员**（按声明顺序排列，可能有对齐填充），外加一个隐藏的虚表指针（类有虚函数时）。
- 成员函数、静态成员、类型别名不占对象空间；**非静态 `const` 成员仍然占对象空间**，只是不能改。
- 空类 `sizeof` 是 1，不是 0——标准要求每个对象有唯一地址。

```cpp
int main() {
    Student a, b;
    a.setAge(18);
    b.setAge(20);      // 各改各的，互不影响
}
```

封装：数据成员一般设为 `private`，只通过 `public` 成员函数读写，外部改不了内部实现。`class` 默认 `private`，`struct` 默认 `public`（见 2.1）。

示例代码见 [class_test.cpp](Learning_files/07-class/class_test.cpp)。你的 `animal` 里 `name` / `age` 还是 public，练习时把它们改成 private，再通过 `eat()` / `sleep()` 访问。

参考：老师《第二天 5-类与对象》。

</details>


#### 2.7. this 指针（🟢 已掌握）

<details>
<summary>点击展开</summary>

一句话：`this` 是成员函数里指向「当前对象」的指针，编译器偷偷传给每个非静态成员函数。

```cpp
class Dish {
    std::string m_name;
    int m_price;
public:
    Dish(std::string name, int price) {
        this->m_name = name;    // 参数和成员同名，靠 this 区分
        this->m_price = price;
    }
    Dish& setName(std::string m_name) { this->m_name = m_name; return *this; }
    Dish& setPrice(int m_price) { this->m_price = m_price; return *this; }
};
```

- 类型：非 const 成员函数里是 `Dish*`，const 成员函数里是 `const Dish*`（所以 const 函数改不了成员）。
- 静态成员函数没有 `this`——它不属于任何对象。
- `this` 不能被赋值（`this = ...` 编译错误）。

**返回 `*this` 实现链式调用**：

```cpp
int main() {
    Dish d2("Mutton", 50);
    d2.setPrice(200).setName("Beef");   // 每次返回同一个对象的引用，可以继续点
}
```

**自赋值判断**：`if (this != &other)`，用于 `operator=`，防止 `a = a` 把自己的资源先释放掉。

坑：通过空指针调用成员函数，只要函数里访问了成员，就会解引用空 `this`，直接段错误。

你的 `comparePrice(Dish& other)` 里 `return *this;` / `return other;` 也是 `this` 的用法。

示例代码见 [this_ptr_exer.cpp](Learning_files/13-this_ptr/this_ptr_exer.cpp)。

参考：老师《第四天 3-this 指针》。

</details>


#### 2.8. 拷贝赋值运算符（🟡 持续关注）

一句话：`operator=` 负责「已经存在的对象」之间的赋值，默认版本是浅拷贝。

```cpp
#include <cstring>   // std::memcpy

class Buffer {
public:
    Buffer& operator=(const Buffer& other) {
        if (this == &other) return *this;      // ① 挡掉 a = a
        char* p = new char[other.len_];        // ② 先分配，成功后再释放
        std::memcpy(p, other.data_, other.len_);
        delete[] data_;
        data_ = p;
        len_  = other.len_;
        return *this;                          // ③ 返回 *this，支持 a = b = c
    }
private:
    char* data_ = nullptr;
    size_t len_ = 0;
};
```

三个细节都建议写（前两个保正确性，第三个保接口一致）：

| 细节 | 不写的后果 |
| :--- | :--- |
| `if (this == &other)` | 这段代码先 new / 拷贝再 delete，`a = a` 不会崩，但会多做一次分配；如果实现写成先 delete 再拷贝，就会读已释放内存 |
| 先 `new` 成功再 `delete` 旧资源 | 反过来先 delete 再 new，new 抛异常时对象已被破坏，之后析构会二次释放 |
| 返回 `*this` | `a = b = c` 编不过，或凭空多一次拷贝 |

- 默认 `operator=` 逐个成员赋值，指针成员只抄地址 → 浅拷贝，和默认拷贝构造一样危险（见 2.3）。
- 只要写了析构、拷贝构造、拷贝赋值中的任意一个，另外两个通常也要写（Rule of Three）。
- 不允许复制的资源（fd、socket、锁）直接把两个都 `= delete`。

参考：老师《第四天 2-拷贝构造与拷贝赋值》。

示例代码见 [Message_class.hpp](Learning_files/12-copy_constructor/Message_class.hpp)、[Message_test.cpp](Learning_files/12-copy_constructor/Message_test.cpp)。你的 `Message::operator=` 目前只声明没实现，可以对着 `Message_test.cpp` 补自赋值和连续赋值。


#### 2.9. 单继承的对象模型（🟡 持续关注）

一句话：派生类对象 = 一个基类子对象 + 自己的成员；基类子对象先构造。

```cpp
class Base {
public:
    Base() { }          // 派生类没写初始化列表时，自动调用这个
    int b_ = 0;
};

class Derived : public Base {
public:
    Derived() : Base(), d_(0) { }   // 显式调用基类构造
    int d_ = 0;
};
```

- 内存布局：基类子对象通常放在最前面，派生类自己的成员跟在后面（单继承）。
- 派生类构造函数**必须**让基类先构造：不写就调基类默认构造；基类没有默认构造时，必须在初始化列表里显式调用。
- 析构顺序相反：先析构派生类，再自动调用基类析构。
- 派生类指针可以隐式转成基类指针 / 引用（向上转型），反过来要 `static_cast` / `dynamic_cast`。

```cpp
int main() {
    Derived d;
    Base* p = &d;      // 隐式向上转型，安全
    p->b_;             // 只能访问基类那一部分

    Base copy = d;     // 按值复制：只复制基类子对象，派生部分被切掉（对象切片）
}
```

坑：按值传递派生类对象会发生**对象切片**，多态失效（见 2.14），参数应写 `Base&` 或 `Base*`。

示例代码见 [derived_class.cpp](Learning_files/15-derived_class/derived_class.cpp)。你的 `DerivedPub : public Base` 就是单继承；它还没写构造函数，练习时可以补一个 `DerivedPub() : Base() {}` 验证“基类先构造”。

参考：老师《第五天 1-单继承》。


#### 2.10. 多继承与二义性（🟢 已掌握）

<details>
<summary>点击展开</summary>

一句话：多继承就是一个派生类里塞进多个基类子对象，同名成员要靠基类名区分。

```cpp
class Payment { public: void pay(); };
class Order   { public: void pay(); };

class OnlineOrder : public Payment, public Order {
public:
    void test() {
        // pay();                 // 二义性：不知道调哪个
        Payment::pay();           // 用基类名限定
    }
};
```

- 每个基类在派生类对象里都有独立的子对象，按继承列表顺序排列。
- 不同基类的同名成员会冲突，必须写 `基类名::成员`。
- 派生类指针转成不同基类指针时，地址可能不同（除第一个基类外要做偏移），编译器自动处理。
- 菱形继承：`D` 同时继承 `B1`、`B2`，而 `B1`、`B2` 都继承 `A`，`D` 里会有两份 `A`，访问 `A` 的成员二义，还浪费空间。

```cpp
class A { public: int x_; };
class B1 : virtual public A { };   // 虚继承：B1、B2 共享同一份 A
class B2 : virtual public A { };
class D  : public B1, public B2 { };

int main() {
    D d;
    d.x_ = 1;    // 只有一份 A，不二义
}
```

虚继承让最底层的派生类负责构造虚基类，日常业务代码里应优先用组合代替多继承。

示例代码见 [multi_inherit.cpp](Learning_files/15-derived_class/multi_inherit.cpp)。你的 `OnlineOrder : public Payment, public Order` 会先构造 `Payment`、再构造 `Order`，和继承列表顺序一致。

参考：老师《第五天 2-多继承》。

</details>


#### 2.11. 构造 / 析构调用次序（🟢 已掌握 · 📝 待练习）

<details>
<summary>点击展开</summary>

一句话：构造是「基类 → 成员 → 自己」，析构完全反过来。

含基类和成员对象时，构造顺序固定为：

1. 基类子对象，按**继承列表**的顺序（多继承）
2. 成员对象，按**类内声明**的顺序
3. 派生类自己的构造函数体

```cpp
class Member { public: Member() { std::cout << "Member\n"; } };
class Base   { public: Base()   { std::cout << "Base\n"; } };

class Derived : public Base {
public:
    Derived() { std::cout << "Derived\n"; }
private:
    Member m_;      // 声明在类里，构造在 Base 之后
};

int main() {
    Derived d;
    // 输出：Base → Member → Derived
}
```

析构顺序：`Derived` → `Member` → `Base`。

- 初始化列表里写的顺序**不影响**构造顺序；真正决定顺序的是继承列表和成员声明顺序。写反了 `-Wreorder` 会警告。
- 多继承时，基类按继承列表从左到右构造；有虚基类时，虚基类最先构造。

示例代码见 [multi_inherit.cpp](Learning_files/15-derived_class/multi_inherit.cpp)。你的 `OnlineOrder` 构造函数里写了 `Payment(p)` 和 `Order(...)`，但真正顺序仍由继承列表 `public Payment, public Order` 决定。

另一个练习：[12-10_exer.cpp](Learning_files/00-comprehensive_exer/12-10_exer.cpp) 里 `new TCPServer()` 会先打印 `Server 构造`、再打印 `TCPServer 构造`，`delete` 时反过来。

参考：老师《第五天 3-调用次序》。

</details>


#### 2.12. 运算符重载（🟡 持续关注）

一句话：运算符重载就是给 `operator@` 写一个函数，让对象能像内置类型一样运算。

学习顺序：先看 1.7 的 `<<` / `>>`、1.11 的重载决议，再回来看 2.8 的 `operator=` 和 2.13 的友元。

```cpp
a + b;   // 成员函数写法：a.operator+(b)
         // 全局函数写法：operator+(a, b)
```

```cpp
class Order {
public:
    // 重载 +=：order += "item3";
    Order& operator+=(const std::string& item) {
        items_.push_back(item);
        return *this;            // 返回引用，支持连续 +=
    }
private:
    std::vector<std::string> items_;
};

class OnlineOrder : public Order {
public:
    // 重载 ==：比较两个订单号
    bool operator==(const OnlineOrder& other) const {
        return order_id_ == other.order_id_;
    }
private:
    std::string order_id_;
};
```

```cpp
int main() {
    Order order;
    order += "item3";   // 调用 Order::operator+=
}
```

规则：

- **可重载**：算术 `+ - * / %`、关系 `== != < > <= >=`、逻辑 `&& || !`、位运算 `& | ^ ~ << >>`、赋值 `= += -=`、自增自减 `++ --`、下标 `[]`、函数调用 `()`、箭头 `->`。
- **不可重载**：`.`、`.*`、`::`、`?:`、`sizeof`、`typeid`、`alignof` 等。
- 不能创造新运算符；不能改优先级、结合性、操作数个数；至少有一个操作数是类 / 枚举类型。
- `=`、`[]`、`()`、`->` 必须是成员函数；`<<` / `>>` 做流输入输出时通常写成全局函数（常配 `friend`）。

坑：`operator+=` / `operator=` 要返回 `*this` 的引用才能连续写；`operator==` 返回 `bool`；`operator+` 返回新对象，按值返回。`operator=` 的细节见 2.8。

示例代码见 [operation_overloading.cpp](Learning_files/16-operation_overloading/operation_overloading.cpp)。

参考：[老师《第五天 4-运算符重载》](https://share.note.youdao.com/ynoteshare/index.html?id=76b9c42355f5a2facfd5b58721efd58b&type=notebook#/WEB81ed30c92f78f06a6a8685e0941b857e/5BF6BA75CCB6451982F9E4608413874E)。


#### 2.13. 友元（🟡 持续关注）

一句话：友元是类主动开的一扇后门，被授权的函数 / 类可以访问私有成员。

```cpp
class Complex {
    double real, imag;
    // 友元函数：允许下面的非成员函数访问 private 成员
    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
};

std::ostream& operator<<(std::ostream& os, const Complex& c) {
    return os << c.real << " + " << c.imag << "i";
}
```

特性：

- **单向**：A 把 B 当友元，不代表 B 把 A 当友元。
- **非传递**：A 信任 B、B 信任 C，A 不自动信任 C。
- **不继承**：基类的友元不会自动成为派生类的友元。
- **不是成员**：友元函数没有 `this`，对象要通过参数传进来。
- 友元声明写在 `public` / `private` / `protected` 哪个区都一样，权限不受影响。

典型用途：重载流运算符。`cout << obj` 的左操作数是 `ostream`，不可能写成成员函数，只能写成全局函数；又要读 `obj` 的私有成员，所以声明为友元。

**友元类**则是一次授权整个类：

```cpp
class Player { /* ... */ };

class Enemy {
    friend Player;        // C++11 起合法，等价于 friend class Player;
};
```

补充：`friend Player;` 和 `friend class Player;` 等价，前提是 `Player` 已经声明；后者是更传统的写法。

代价：友元破坏封装、增加耦合，能通过 `public` 接口解决就不要开友元。

示例代码见 [friend_function.cpp](Learning_files/17-friend_function/friend_function.cpp)、[class_exer.cpp](Learning_files/18-friend_class/class_exer.cpp)。

参考：老师《第五天 5-友元》。


#### 2.14. 多态与虚函数（🟡 持续关注）

一句话：多态就是「同一句调用，根据对象的真实类型执行不同版本」，靠虚函数在运行时决定。

**静态绑定 vs 动态绑定**：

| | 绑定时机 | 触发条件 |
| :--- | :--- | :--- |
| 静态绑定 | 编译期 | 普通函数、非虚函数、按值调用 |
| 动态绑定 | 运行期 | 虚函数 + 通过基类指针 / 引用调用 |

```cpp
class Shape {
public:
    virtual void draw() const { std::cout << "Shape\n"; }
    virtual ~Shape() { }                 // 基类析构必须是 virtual
};

class Circle : public Shape {
public:
    void draw() const override { std::cout << "Circle\n"; }
};

void render(const Shape& s) { s.draw(); }   // 引用：动态绑定

int main() {
    Circle c;
    render(c);          // 输出 Circle
}
```

多态成立三个条件：

1. 有继承关系；
2. 派生类重写（override）基类的虚函数，签名一致；
3. 通过基类指针或引用调用，不能按值。

**虚函数表机制**：

- 每个含虚函数的类有一张虚函数表（vtable），存着各个虚函数的地址；派生类重写后，表里换成派生类的函数地址。
- 每个对象里有一个隐藏的虚表指针（vptr），指向所属类的 vtable。
- 调用 `p->draw()` 时：取 `p` 的 vptr → 找到 vtable → 取出 `draw` 的地址 → 跳转执行。

**虚析构**：`delete base_ptr;` 时，只有基类析构是 `virtual`，才会接着调用派生类析构；否则派生类那部分资源泄漏（见 2.2 第 6 条）。

**对象切片**：`void f(Shape s)` 按值传参只复制基类部分，虚函数失效；要写 `Shape&` 或 `Shape*`。

- `override` 让编译器检查签名是否真的重写；`final` 禁止继续重写 / 继承。
- 纯虚函数 `virtual void draw() = 0;` 让类变成抽象类，不能实例化，只能当接口用。

坑：构造函数和析构函数里调用虚函数不会多态——那时派生类部分还没构造好 / 已经析构了。

##### 对应练习

```cpp
EchoHandler echo;
LoginHandler login("alice");

IHandler* hs[2] = {&echo, &login};   // 基类指针数组装不同派生类
for (int i = 0; i < 2; ++i) {
    hs[i]->handle(STDOUT_FILENO, "hello");   // 同一句调用，两种输出
}
```

`IHandler` 的定义见 2.15。示例代码见 [abstract_class.cpp](Learning_files/19-abstract_class/abstract_class.cpp)。

参考：老师《第五天 6-多态》。


#### 2.15. 抽象类（🟡 持续关注）

一句话：含至少一个**纯虚函数**的类叫抽象类，不能创建对象，只能当基类。

```cpp
class IHandler {
public:
    virtual ~IHandler() {}   // 接口类必须有虚析构（见 2.17）

    // 纯虚函数：只声明不实现，强制派生类给出自己的版本
    virtual void handle(int fd, const std::string& msg) const = 0;
    virtual std::string name() const = 0;
};

class EchoHandler : public IHandler {
public:
    void handle(int fd, const std::string& msg) const override {
        dprintf(fd, "ECHO: %s\n", msg.c_str());   // dprintf：printf 的“写进 fd 版”
    }
    std::string name() const override { return "EchoHandler"; }
};

int main() {
    // IHandler h;             // 错误：抽象类不能实例化
    EchoHandler echo;
    IHandler* p = &echo;       // 基类指针指向派生类
    p->handle(1, "hello");     // 动态绑定：输出 ECHO: hello
}
```

- 纯虚函数语法：`virtual 返回值 函数名(参数) = 0;`，可以有函数体，但一般不需要。
- 派生类必须实现**所有**纯虚函数；漏一个，派生类自己也会变成抽象类。
- 抽象类可以有构造函数（供派生类调用）、普通成员函数、成员变量，只是不能直接创建对象。
- 抽象类可以有指针 / 引用：`IHandler*`、`IHandler&` 用来统一操作所有派生类，这是多态的接口层。
- 接口类：只有纯虚函数 + 虚析构，没有数据成员，通常再配一个 `I` 前缀（如 `IHandler`）。

坑：`IHandler h;`、`new IHandler` 都编译不过；抽象类的构造函数只能由派生类在初始化列表里调用。

示例代码见 [abstract_class.cpp](Learning_files/19-abstract_class/abstract_class.cpp)。

参考：老师《第六天 1-抽象类》。


#### 2.16. 虚拟继承（🟡 持续关注）

一句话：菱形继承里让多个中间基类**共享同一份祖先子对象**，靠 `virtual` 继承实现。

```cpp
class MenuItem {
protected:
    int price;
    std::string name;
public:
    // 故意不提供默认构造：虚基类必须由最派生类显式初始化
    MenuItem(int price, const std::string& name) : price(price), name(name) {}
    virtual ~MenuItem() {}
    virtual void showDishes() const = 0;
};

class HotFood : public virtual MenuItem {
protected:
    int pungency_degree;
public:
    HotFood(int price, const std::string& name, int pungency)
        : MenuItem(price, name), pungency_degree(pungency) {}
    void showDishes() const override { /* 打印热菜 */ }
};

class ColdFood : public virtual MenuItem {
protected:
    int capacity;
public:
    ColdFood(int price, const std::string& name, int capacity)
        : MenuItem(price, name), capacity(capacity) {}
    void showDishes() const override { /* 打印凉菜 */ }
};

class MixedPlatter : public HotFood, public ColdFood {
public:
    // 虚基类由最派生类初始化；HotFood / ColdFood 里的 MenuItem(...) 会被忽略
    MixedPlatter(int price, const std::string& name, int pungency, int capacity)
        : MenuItem(price, name),
          HotFood(price, name, pungency),
          ColdFood(price, name, capacity) {}
    void showDishes() const override { /* 打印拼盘 */ }   // 两条继承路径都有，必须自己重写
};

int main() {
    MixedPlatter dish(58, "招牌拼盘", 50, 80);
    MenuItem* p = &dish;   // 只有一份 MenuItem，转换合法
}
```

如果不加 `virtual`，普通多继承的菱形问题：

- `MixedPlatter` 里有两份 `MenuItem` 子对象（HotFood 一份、ColdFood 一份）→ 数据冗余；
- `dish.name` 不知道访问哪一份 → 二义性；
- `MenuItem* p = &dish;` 有两条转换路径 → 编译错误。

虚拟继承的内存与构造：

- 编译器给含虚继承的类生成**虚基类表**（vbtable），对象里放**虚基类指针**（vbptr），记录虚基类子对象的偏移；访问 `name` 时通过偏移间接寻址。
- 虚基类由**最底层派生类**直接构造，中间类的初始化列表里对 `MenuItem` 的构造会被忽略（但代码仍要写，因为 `HotFood` / `ColdFood` 也可能单独被实例化）。
- 构造顺序：虚基类 → 非虚基类（按继承列表）→ 成员 → 派生类自身；析构完全相反。
- 虚继承**不一定省内存**：`sizeof(MixedPlatter)` 反而可能更大，多出来的是虚基类指针。

**两个 `virtual` 不是一回事**：

| 写在哪 | 管什么 | 什么时候决定 |
| :--- | :--- | :--- |
| 继承列表 `public virtual MenuItem` | 基类子对象存几份 | 编译期，影响内存布局 |
| 函数声明 `virtual void showDishes()` | 运行时调哪个版本 | 运行期，多态 |

坑：虚拟继承会改变对象布局和指针偏移，能不用就不用；业务代码优先用组合代替菱形继承。

示例代码见 [derived_virtual.cpp](Learning_files/20-derived_virtual/derived_virtual.cpp)、[derived_virtual_exer.cpp](Learning_files/20-derived_virtual/derived_virtual_exer.cpp)。

参考：老师《第六天 2-虚拟继承》。


#### 2.17. 虚析构函数（🟡 持续关注）

一句话：基类析构声明为 `virtual` 后，`delete 基类指针` 才会先调用派生类析构，再调用基类析构。

```cpp
class Server {
    char* buffer_;
public:
    Server(std::size_t size = 1024) : buffer_(new char[size]) {
        std::cout << "Server 构造\n";
    }
    virtual ~Server() {                 // 关键：虚析构
        delete[] buffer_;
        std::cout << "~Server 析构\n";
    }
};

class TCPServer : public Server {
    char* stream_;
public:
    TCPServer() : Server(1024), stream_(new char[512]) {
        std::cout << "TCPServer 构造\n";
    }
    ~TCPServer() {
        delete[] stream_;
        std::cout << "~TCPServer 析构\n";
    }
};

int main() {
    Server* p = new TCPServer();
    delete p;
    // 输出：Server 构造 → TCPServer 构造 → ~TCPServer → ~Server
}
```

如果 `~Server()` 不是虚函数：

- `delete p;` 按指针的静态类型 `Server*` 调用 `~Server()`；
- `TCPServer` 的析构不会执行，`stream_` 这块资源直接泄漏；
- 派生类成员也不会被析构，这种删除行为属于未定义行为。

什么时候必须虚析构：

| 场景 | 是否需要 |
| :--- | :--- |
| 类可能被继承，且可能通过基类指针 `delete` | 必须 |
| 抽象类 / 接口类 | 必须（即使当前没有派生类） |
| 类不被继承，或从不通过基类指针删除 | 不需要 |

- 虚析构依赖虚函数表：派生类的虚表里存的是派生类析构地址，`delete` 时动态绑定到最底层的析构，然后沿继承链自动向上调用。
- 只要类里有虚函数，通常就应该把析构也写成 `virtual`。
- `override` 用在析构上可以，但更常见的是只在基类写 `virtual`，派生类写 `~TCPServer()` 即可。

坑：构造函数 / 析构函数里调用虚函数不会多态（见 2.14）。

示例代码见 [virtual_deconstruction.cpp](Learning_files/21-virtual_deconstruction/virtual_deconstruction.cpp)、[12-10_exer.cpp](Learning_files/00-comprehensive_exer/12-10_exer.cpp)。

参考：老师《第六天 3-虚析构函数》。


### **3. 内存管理**
#### 3.1. 进程的内存布局（📝 待练习）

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
DynamicArr *p = new DynamicArr(10, 0);   // ① operator new(sizeof(DynamicArr)) 申请空间
                                         // ② 在这块内存上调用 DynamicArr(10, 0)
                                         // ③ 返回对象地址
```

- 指针变量 `p` 自己还在栈上，堆上的是那个对象；`p` 只是存着它的地址。
- `delete p;` 是镜像的两步：先调析构函数 `~DynamicArr()`，再归还内存。
- 对比 `malloc(sizeof(DynamicArr))`：只申请空间、**不调用构造函数**，所以 `new` 配 `delete`、`malloc` 配 `free`，两套不能混。
- 括号有区别：`new int;` 未初始化、`new int();` 零初始化、`new int(5);` 初始化为 5。对带用户默认构造的类通常没差别；但对聚合类型（如 `struct P { int x; };`），`new P;` 不初始化，`new P();` 会零初始化。
- `new[]` 必须配 `delete[]`，配 `delete` 是未定义行为。

```cpp
int* p1 = new int(1);     // 单个
delete p1;

int* arr = new int[10];   // 数组
delete[] arr;
```

示例代码见 [mem_management.cpp](Learning_files/09-mem_manage/mem_management.cpp)。你的 `DynamicArr` 在构造函数里 `new int[capacity]`，析构里 `delete[] arr`，就是这一节的完整闭环。

### **4. 系统编程**
#### 4.1. 非阻塞 I/O（📝 待练习）

把文件描述符设为非阻塞后，调用同样的 `read` / `recv` / `write`，如果数据没准备好（写方向是内核缓冲区已满），系统调用不会阻塞等待，而是立即返回 `-1`，并把 `errno` 置为 `EAGAIN` 或 `EWOULDBLOCK`（Linux 上两者是同一个值）。程序可以继续做别的事，通常配合 select/poll/epoll/kqueue 等多路复用使用（poll 见 4.2）。


#### 4.2. poll 多路复用（🟡 持续关注）

一句话：`poll` 把多个 fd 一起交给内核等待，谁就绪就返回谁，不需要为每个 fd 开一个线程。

```cpp
#include <poll.h>
#include <cstdio>   // perror

int main() {
    struct pollfd fds[2];

    fds[0].fd = 0;            // stdin
    fds[0].events = POLLIN;   // 关心“可读”
    fds[0].revents = 0;

    fds[1].fd = 1;            // stdout
    fds[1].events = POLLIN;   // 想等“可写”应该用 POLLOUT
    fds[1].revents = 0;

    int ret = poll(fds, 2, -1);   // -1：一直等；返回就绪的 fd 个数
    if (ret == -1) {
        perror("poll");
        return -1;
    }

    for (int i = 0; i < 2; ++i) {
        if (fds[i].revents & POLLIN) {
            // fds[i].fd 现在可读
        }
    }
    return 0;
}
```

**`struct pollfd` 三个字段**：

| 字段 | 方向 | 含义 |
| :--- | :--- | :--- |
| `fd` | 传入 | 要监视的文件描述符；写 `-1` 表示忽略这一项 |
| `events` | 传入 | 关心什么事件，如 `POLLIN`（可读）、`POLLOUT`（可写） |
| `revents` | 传出 | 内核填回实际发生的事件 |

**`timeout` 三种取值**：

- `-1`：一直阻塞，直到有 fd 就绪
- `0`：立即返回，只检查一次（轮询）
- `>0`：最多等这么多毫秒

**返回值**：

- `>0`：就绪的 fd 个数
- `0`：超时，没有 fd 就绪
- `-1`：出错，看 `errno`

**常用事件**：`POLLIN` 可读、`POLLOUT` 可写、`POLLERR` 出错、`POLLHUP` 对端挂断、`POLLNVAL` fd 无效。

**和 select / epoll 的区别**：

- 比 `select` 好：没有 `FD_SETSIZE`（通常 1024）上限，`events` / `revents` 分开，不用每次重新填。
- 比 `epoll` 差：每次调用都要把整个数组传给内核并线性扫描，fd 很多时效率低；epoll 用事件回调，适合高并发。

坑：

- 每次 `poll` 返回后，`revents` 会被内核重写，不能拿上一轮的值判断。
- 你的 `poll_test.cpp` 给 stdout（fd 1）关注的是 `POLLIN`，但 stdout 一般只可写；想等“能写”应该写 `POLLOUT`。stdin（fd 0）用 `POLLIN` 是对的。
- `poll` 返回 `>0` 只说明“有事件”，还要自己检查每个 `revents`，并处理 `POLLERR` / `POLLHUP`。

示例代码见 [poll_test.cpp](Learning_files/22-poll_test/poll_test.cpp)。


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


### **6. 现代 C++ 语法**

#### 6.1. auto 类型推导（🟡 持续关注 · 📝 待练习）

一句话：`auto` 让编译器根据初始值自动推导变量类型，但**必须初始化**，推导完类型就固定。

```cpp
auto num = 100;                    // int
auto ch = 'a';                     // char
auto s = std::string("hello");     // std::string

auto a = 10;
a = 3.14;                          // a 仍是 int，小数被截断
```

- `auto x;` 编译错误：没有初始值，编译器推不出来。
- 类型一旦确定不会变，`auto` 不是“万能变量”。
- 类型名很长时最有用：迭代器、容器元素、lambda 返回值。
- 想保留引用 / const 要自己写：`auto&`、`const auto&`；裸 `auto` 会丢掉顶层 const 和引用。

参考：老师《第七天 1-关键字 auto》。


#### 6.2. 范围 for（🟡 持续关注 · 📝 待练习）

一句话：`for (元素 : 容器)` 自动遍历每个元素，不用下标和长度。

```cpp
int a[3] = {1, 2, 3};

for (int i : a)         { std::cout << i; }   // 值拷贝，改 i 不影响数组
for (int& i : a)        { i += 10; }          // 引用，能改原数组
for (const auto& i : a) { std::cout << i; }   // 只读，避免大对象拷贝
```

- 适合数组、`std::string`、`vector`、`list` 等支持 `begin()` / `end()` 的对象。
- 需要下标时不能用范围 for，老老实实写 `for (int i = 0; ...)`。
- 遍历大对象用 `const auto&`，别用值拷贝。

参考：老师《第七天 2-范围循环》。


#### 6.3. 四种类型转换（🟡 持续关注 · 📝 待练习）

一句话：C++ 用四个命名转换替代 C 风格强转，边界清晰、意图明确。

| 转换 | 检查时机 | 用途 | 安全性 |
| :--- | :--- | :--- | :--- |
| `static_cast` | 编译期 | 基础类型互转、向上转型、`void*` 转具体指针 | 较高 |
| `dynamic_cast` | 运行期 | 多态场景向下转型 | 最高 |
| `const_cast` | 编译期 | 增删 `const` / `volatile` | 中等 |
| `reinterpret_cast` | 不检查 | 指针与整数、无关指针互转 | 最低 |

```cpp
class Base { public: virtual ~Base() {} };   // dynamic_cast 要求基类有虚函数
class Derived : public Base {};

double d = static_cast<double>(10);

Base* b = new Derived();
Derived* p = dynamic_cast<Derived*>(b);   // 失败返回 nullptr
if (p) { /* 安全使用 */ }

int num = 10;
const int* cp = &num;
int* p2 = const_cast<int*>(cp);           // 只用于“原本可写、临时被 const”
```

- `dynamic_cast` 要求基类至少有一个虚函数，失败时指针返回 `nullptr`、引用抛 `std::bad_cast`。
- `const_cast` 去掉 const 后修改**本来就是 const** 的对象是未定义行为。
- 优先用这四个，不要用 `(类型)变量` 的 C 风格强转。

参考：老师《第九天 1-类型转换》。


#### 6.4. lambda 表达式（🟡 持续关注 · 📝 待练习）

一句话：lambda 是“没有名字的函数对象”，可以捕获外部变量，适合一次性小逻辑。

```cpp
// [捕获列表](参数) mutable -> 返回值 { 函数体 }
int a = 10, b = 20;
[a, &b]() { b = 100; std::cout << a; }();

std::vector<int> nums = {9, 3, 7};
std::sort(nums.begin(), nums.end(),
          [](int x, int y) { return x > y; });
```

- 捕获列表：`[]` 不捕获、`[=]` 按值捕获全部、`[&]` 按引用捕获全部、`[a, &b]` 混合。
- 按值捕获是定义时拷贝，外部后来改了也不影响；按引用捕获会互相影响。
- `mutable` 允许修改按值捕获的副本。
- 返回值类型通常省略，编译器自动推导。

参考：老师《第九天 2-lambda 函数》。


#### 6.5. 移动语义（🟡 持续关注 · 📝 待练习）

一句话：移动语义把临时对象的堆资源“接管”过来，避免深拷贝。

```cpp
class IntArray {
    int* data;
    int size;
public:
    IntArray(IntArray&& other) noexcept
        : data(other.data), size(other.size) {
        other.data = nullptr;   // 原对象置空，防止二次释放
        other.size = 0;
    }
};
```

- 左值：有名字、能取地址；右值：临时对象、字面量。
- `T&&` 是右值引用；`std::move(x)` 只是把左值转成右值引用，**本身不移动数据**。
- 移动构造 / 移动赋值真正接管资源，原对象变成“有效但未指定”状态，不要再读。
- 移动构造最好加 `noexcept`，否则 `vector` 扩容时可能不敢用移动。
- `T&&` 在模板里是万能引用，配 `std::forward<T>` 做完美转发。

参考：老师《第九天 3-移动语义》。


### **7. 异常与资源管理**

#### 7.1. C++ 异常处理（🟡 持续关注 · 📝 待练习）

一句话：`try` 包住可能出错的代码，`throw` 抛异常，`catch` 按类型接住。

```cpp
try {
    throw std::invalid_argument("参数错误");
}
catch (const std::invalid_argument& e) {
    std::cerr << e.what() << '\n';
}
catch (const std::exception& e) {   // 先细后粗
    std::cerr << e.what() << '\n';
}
```

- 异常会沿调用栈自动向上传播，中间层不用层层判断返回值。
- 标准异常在 `<stdexcept>` / `<exception>`，用 `what()` 取描述。
- `catch (...)` 放最后，接住所有未知异常。
- 捕获用 `const 异常类型&`，避免拷贝和切片。
- 对比错误码：异常不会被忽略，但也不要拿异常做正常流程控制。

参考：老师《第七天 4-C++ 异常处理》。


#### 7.2. 自定义异常（🟡 持续关注 · 📝 待练习）

一句话：自定义异常 = 继承标准异常类 + 重写 `what()`。

```cpp
class ParamException : public std::logic_error {
public:
    explicit ParamException(const std::string& msg)
        : std::logic_error(msg) {}

    const char* what() const noexcept override {
        return std::logic_error::what();
    }
};
```

- 逻辑错误继承 `std::logic_error`，运行时突发错误继承 `std::runtime_error`。
- `what()` 签名固定：`const char* what() const noexcept override`；不重写也能用基类版本，重写可以加自定义前缀。
- 捕获顺序先具体、后 `std::exception`，否则具体 catch 永远轮不到。
- 可以加错误码成员，方便上层区分业务错误。

参考：老师《第七天 5-自定义异常》。


#### 7.3. 文件操作（🟡 持续关注 · 📝 待练习）

一句话：文件流就是连到磁盘的 `cin` / `cout`，语法几乎一样。

| 类型 | 方向 |
| :--- | :--- |
| `ifstream` | 只读 |
| `ofstream` | 只写 |
| `fstream` | 可读可写 |

```cpp
#include <fstream>

std::ofstream out("test.txt");          // 默认覆盖
out << "hello\n";
out.close();

std::ifstream in("test.txt");
if (!in.is_open()) { /* 打开失败 */ }

std::string line;
while (std::getline(in, line)) {
    std::cout << line << '\n';
}
```

- 打开后一定检查 `is_open()`。
- 文本模式用 `<<` / `>>` / `getline`；二进制模式加 `ios::binary`，用 `read()` / `write()`。
- `close()` 会刷新缓冲区；虽然析构也会关，但显式关闭更稳。
- 位置指针：读 `seekg()`、写 `seekp()`，基准 `ios::beg` / `ios::cur` / `ios::end`。

参考：老师《第八天 1-文件操作》。


#### 7.4. 智能指针（🟡 持续关注 · 📝 待练习）

一句话：智能指针是栈上的对象，析构时自动 `delete` 它托管的堆内存。

| 指针 | 所有权 | 适用 |
| :--- | :--- | :--- |
| `unique_ptr` | 独占，禁止拷贝 | 默认首选 |
| `shared_ptr` | 共享，引用计数 | 多处共同持有 |
| `weak_ptr` | 不拥有，不增加计数 | 打破 `shared_ptr` 循环引用 |

```cpp
#include <memory>

std::unique_ptr<int> up(new int(100));
// std::unique_ptr<int> up2 = up;   // 错误：禁止拷贝

std::shared_ptr<int> sp1(new int(66));
std::shared_ptr<int> sp2 = sp1;      // 计数 +1
std::cout << sp1.use_count();        // 2
```

- `unique_ptr` 用 `std::move` 转移所有权，`get()` 只取裸指针不移交。
- 不要用同一个裸指针初始化两个 `shared_ptr`，会 double free。
- 两个对象用 `shared_ptr` 互相指向会循环引用，把其中一个换成 `weak_ptr`。
- 托管后不要再手动 `delete` 内部裸指针。

参考：老师《第八天 2-智能指针》。


### **8. 模板与 STL**

#### 8.1. 类模板（🟡 持续关注 · 📝 待练习）

一句话：类模板是“类的蓝图”，把类型抽成 `T`，用时再指定具体类型。

```cpp
template <typename T>
class Box {
    T data;
public:
    void set(T value) { data = value; }
    T get() { return data; }
};

Box<int> a;
Box<std::string> b;
```

- 实例化通常要显式写 `Box<int>`；类模板不像函数模板那样能从参数自动推导（C++17 起部分场景可由构造函数实参推导）。
- 类模板的成员函数实现通常要放在头文件里，拆到 `.cpp` 会链接找不到（除非在 `.cpp` 里显式实例化所有用到的类型）。
- 类外定义成员要带 `template <typename T>` 和 `Box<T>::`。
- 每种实例化的静态成员各一份；全特化 `template <> class Box<const char*>` 可给特殊类型开小灶。

参考：老师《第八天 3-类模板》。


#### 8.2. vector 动态数组（🟡 持续关注）

一句话：`vector<T>` 是自动扩容的连续数组，尾部增删快，支持下标随机访问。

```cpp
#include <vector>

std::vector<int> v = {1, 2, 3};
v.push_back(4);          // 尾部追加
v.emplace_back(5);       // 原地构造，少一次拷贝

v[0];                    // 不检查越界
v.at(1);                 // 越界抛异常

v.size();                // 元素个数
v.capacity();            // 当前容量
for (const auto& x : v) { std::cout << x; }
```

- `size()` 是元素个数，`capacity()` 是不扩容能装多少。
- 中间 `insert` / `erase` 要移动后面所有元素，复杂度 O(n)。
- 扩容通常按 1.5~2 倍增长，扩容后原有迭代器全部失效。
- 传参用 `const std::vector<T>&`，避免整份拷贝。

示例代码见 [test_vector.cpp](Learning_files/02-stl_containers/test_vector.cpp)、[start.cpp](Learning_files/02-stl_containers/start.cpp)。

参考：老师《第七天 3-动态数组 vector》《第十天 1-标准模板库》。


#### 8.3. map / unordered_map（🟡 持续关注）

一句话：键值对容器，用键快速找值；`map` 有序，`unordered_map` 哈希无序但更快。

| 容器 | 底层 | 有序 | 查找 |
| :--- | :--- | :--- | :--- |
| `map` | 红黑树 | 按键升序 | O(log n) |
| `unordered_map` | 哈希表 | 无序 | 平均 O(1) |

```cpp
#include <unordered_map>

std::unordered_map<int, std::string> m;
m[1] = "番茄牛腩饭";            // 键不存在会插入
m.insert({2, "宫保鸡丁"});

auto it = m.find(1);            // 找不到返回 end()
if (it != m.end()) { std::cout << it->second; }

m.count(2);                     // 存在返回 1，否则 0
m.erase(1);
```

- 只读查找用 `find`，不要用 `[]`，因为 `[]` 会悄悄插入默认值。
- `map` 的键要支持 `<`；`unordered_map` 的键要支持哈希，自定义类型要自己写哈希。
- 遍历用 `for (const auto& pair : m)`，`pair.first` 是键，`pair.second` 是值。

示例代码见 [test_map.cpp](Learning_files/02-stl_containers/test_map.cpp)、[test_set.cpp](Learning_files/02-stl_containers/test_set.cpp)。

参考：老师《第十天 1-标准模板库》。


#### 8.4. queue / stack（🟡 持续关注 · 📝 待练习）

一句话：`queue` 先进先出，`stack` 后进先出，都是容器适配器，只暴露两端操作。

```cpp
#include <queue>
#include <stack>

std::queue<int> q;
q.push(1); q.push(2);
q.front();      // 1
q.pop();        // 删除队首，不返回值

std::stack<int> s;
s.push(1); s.push(2);
s.top();        // 2
s.pop();
```

- `pop()` 只删除不返回，取值要先 `front()` / `top()`。
- 不支持迭代器、不能随机访问。
- `queue` 适合订单排队、消息处理；`stack` 适合撤销、括号匹配。

参考：老师《第十天 1-标准模板库》。


#### 8.5. 算法与迭代器（🟡 持续关注 · 📝 待练习）

一句话：迭代器是容器和算法之间的“通用指针”，算法只认迭代器，不认容器。

```cpp
#include <algorithm>

std::vector<int> v = {3, 1, 2};

std::sort(v.begin(), v.end());          // 升序
std::sort(v.begin(), v.end(),
          [](int a, int b) { return a > b; });   // 降序

auto it = std::find(v.begin(), v.end(), 2);
if (it != v.end()) { /* 找到 */ }

v.erase(std::remove_if(v.begin(), v.end(),
                       [](int x) { return x < 2; }),
        v.end());
```

- `begin()` 指向第一个元素，`end()` 指向最后一个元素的下一个位置。
- `find` 按值找，`find_if` 按条件找；找不到返回 `end()`。
- `sort` 默认升序，第三个参数是自定义比较函数。
- 按条件删除用 `erase(remove_if(...), end())`，`remove_if` 只搬移不删除。
- `vector` / `string` 是随机访问迭代器；`list` / `map` 是双向；`unordered_map` 是前向。

参考：老师《第十天 1-标准模板库》。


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
