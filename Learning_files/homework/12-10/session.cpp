#include "session.hpp"

// 第三题：纯虚析构为什么还必须写函数体？
//
// 1. 派生类的析构必须链式调用基类析构（~EchoSession 末尾要调 ~Session），
//    这个调用是**静态绑定**的，编译出的指令直接引用 Session::~Session 这个符号。
// 2. 纯虚只表示「Session 不能被实例化」，不表示这个函数不需要定义；
//    派生类照样要调用它，所以必须有实体，否则链接期找不到符号。
// 3. 注意一个细节：抽象类自己的虚表里，析构占的两个槽位填的是 __cxa_pure_virtual，
//    并不是 Session::~Session 的地址（因为 Session 永远不会作为完整对象存在）。
//    所以定义它的理由不是“填虚表”，而是“给派生类的析构调用提供符号”。
//
// 实测 g++ -fdump-lang-class 看到的虚表：
//   Vtable for Session            Vtable for EchoSession
//   16  __cxa_pure_virtual        16  EchoSession::~EchoSession
//   24  __cxa_pure_virtual        24  EchoSession::~EchoSession
//   32  __cxa_pure_virtual        32  EchoSession::onReadable
//   ...
//
// nm 显示编译器为析构生成了三个版本：
//   D0（deleting destructor，delete 用）、D1（complete，完整析构）、D2（base，基类子对象析构）。
//   只有 D0/D1 进虚表，D2 不进表，但派生类析构会直接调它——缺的就是这个 D2。
//
// 实测：把下面的函数体删掉再编第一题，g++ 13.3.0 / Ubuntu 24.04 的链接错误原文如下
// （省略了 (.text._ZN11EchoSession...) 这串符号修饰，其余保持原样）：
//
//   /usr/bin/ld: /tmp/cczVjrfF.o: in function `EchoSession::EchoSession(int, std::__cxx11::basic_string<char, ...> const&)':
//   q1_abstract_class.hpp:57: undefined reference to `Session::~Session()'
//   /usr/bin/ld: /tmp/cczVjrfF.o: in function `EchoSession::~EchoSession()':
//   q1_abstract_class.hpp:59: undefined reference to `Session::~Session()'
//   collect2: error: ld returned 1 exit status
//
// 注意报错点落在 ~EchoSession 上：派生类析构需要调用基类析构，所以缺的是基类那一份定义。
Session::~Session() {}
