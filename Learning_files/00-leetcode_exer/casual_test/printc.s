# ============================================================================
# printc.s —— 由 `gcc -S printc.c` 生成的 x86-64 (AT&T 语法) 汇编
# 对应 C 源码：
#     #include <stdio.h>
#     int main() { printf("hello world\n"); return 0; }
#
# 本文件每一行都是「汇编器伪指令(directive)」或「真实指令」，
# 注释统一用 # 开头。阅读顺序建议：先看函数体(第 60 行附近)，
# 再回头看段声明和数据定义。
# ============================================================================

	.file	"printc.c"
# ^ 伪指令：把原始源文件名写进 .file 符号(调试信息 DWARF 用)，
#   gdb 报错/回溯时才能定位到 "printc.c"。不影响生成的机器码。

	.text
# ^ 伪指令：切换到 .text 段 —— 「存放可执行指令」的代码段。
#   段是 ELF 文件的分区，.text 是只读+可执行的，代码必须放这里。

	.section	.rodata
# ^ 伪指令：切换到 .rodata 段 —— 只读数据段(Read-Only Data)。
#   字符串常量放这里，运行期不可写，OS 会把它映射为只读页。

.LC0:
# ^ 标签(label)：一个地址的符号名。"L" 开头表示 local(局部)，
#   不会进符号表，只在汇编/链接内部可见；C0 是编译器自动编号。
#   它标记了 "hello world" 这个字符串常量的起始地址。

	.string	"hello world"
# ^ 伪指令：在这里存放一个以 '\0' 结尾的字节串，共 12 字节。
#   注意两种优化点：
#   1) C 里的 printf("hello world\n") 被优化成 puts()，因为它只打印
#      一个字符串且以 '\n' 结尾 —— puts 会自动补换行。
#   2) 所以这里省掉了源码中的 \n，换行由 puts 负责。
#   你可以用 `objdump -s -j .rodata printc` 看到这段字节。

	.text
# ^ 伪指令：切回代码段，准备写函数。

	.globl	main
# ^ 伪指令：把 main 声明为全局符号(global)，这样链接器和 C 运行时
#   启动代码(crt0)才能找到入口 main。不加这条，符号是局部的。

	.type	main, @function
# ^ 伪指令：告诉汇编器 main 是一个函数类型符号(而不是普通数据)，
#   影响符号表 st_info 字段，调试器和动态链接会用到。

# ---------------------------------------------------------------------------
# 函数体开始
# ---------------------------------------------------------------------------
main:
# ^ main 函数的入口标签，即函数第一条指令的地址。

.LFB0:
# ^ label function begin 0：函数体起始标记，调试信息用(非指令)。

	.cfi_startproc
# ^ 伪指令(CFI)：故事先声明「一个函数从这里开始」。
#   CFI = Call Frame Information，汇编器据此生成 .eh_frame 段，
#   供 1) 异常/栈展开(C++ unwind) 2) gdb 回溯调用栈 3) 性能采样使用。
#   以 .cfi_ 开头的都只是给调试/展开用的元数据，不生成指令。

	endbr64
# ^ 指令：End Branch 64，x86 CET(控制流强制技术) 的「合法跳转目标」标记。
#   只有在开启 -fcf-protection(默认在 Ubuntu 上开启) 时才会出现。
#   它保证间接跳转(call *rax / jmp *rdi)只能落到带这个标记的地方，
#   用于缓解 ROP 类攻击。不支持 CET 的老 CPU 上它被执行成一条 nop。

	pushq	%rbp
# ^ 指令：把调用者的 64 位 rbp(栈帧基址/帧指针)压入栈保存。
#   这是经典的函数序言：入栈后 rsp 减 8。
#   %r 前缀表示 64 位寄存器(q = quad word, 4 字 = 8 字节)。

	.cfi_def_cfa_offset 16
# ^ 伪指令：告诉展开器「当前 CFA(调用帧地址) = rsp + 16」。
#   因为刚 push 了 rbp，栈顶下移 8 字节，CFA 相对 rsp 的偏移从 8 变成 16。
#   CFA 是「进入本函数那一刻的 rsp 值」，回溯时用它还原上一帧。

	.cfi_offset 6, -16
# ^ 伪指令：记录「寄存器编号 6 (x86-64 ABI 里 rbp 的编号) 的旧值
#   保存在 CFA - 16 处」，也就是刚才 push 到栈上的那个位置。回溯时按此恢复。

	movq	%rsp, %rbp
# ^ 指令：rbp = rsp。把当前栈顶设为新的帧指针，之后通过 rbp 定位局部变量
#   和参数就不会受 push/pop 影响。mov 加 q 后缀 = 64 位移动。

	.cfi_def_cfa_register 6
# ^ 伪指令：CFA 现在改为「基于寄存器 6(rbp) 计算」(rbp + 16)，
#   不再随 rsp 变化。函数序言结束的标准收尾动作。

	leaq	.LC0(%rip), %rax
# ^ 指令：lea = load effective address，不读内存，只算地址。
#   .LC0(%rip) 是 RIP 相对寻址：本指令下一条指令地址 + 重定位偏移，
#   这是 PIE(位置无关可执行) 必用的写法，程序加载到任意地址都能算对。
#   结果：rax = "hello world" 这个字符串的首地址。

	movq	%rax, %rdi
# ^ 指令：rdi = rax。rdi 是 System V AMD64 ABI 规定的「第 1 个整型/指针参数」
#   寄存器。所以这一行就是在准备 puts/printf 的第一个实参 s。

	call	puts@PLT
# ^ 指令：调用 puts。
#   @PLT = 通过 PLT(过程链接表) 间接调用，动态链接时用来跳转到
#   libc.so 里的真实地址；第一次调用由动态链接器解析并填充 GOT 表。
#   为什么是 puts 而不是 printf？看 .string 处的说明：编译器发现
#   "只输出一个以 \n 结尾的字符串" 等价于 puts，于是做了这层等价替换。

	movl	$0, %eax
# ^ 指令：eax = 0。l 后缀 = 32 位操作。
#   eax 存放函数返回值(int main 的 return 0)，C 约定返回值放在 eax/rax。
#   写 %eax 而不是 %rax 是惯例：写 32 位会自动清零高 32 位。

	popq	%rbp
# ^ 指令：弹出栈顶恢复调用者的 rbp，同时 rsp 加 8。函数尾声开始。

	.cfi_def_cfa 7, 8
# ^ 伪指令：CFA 的定义改回「寄存器 7(rsp) + 8」，
#   恢复到刚进入函数时的规则，与 .cfi_startproc 之后的状态一致。

	ret
# ^ 指令：返回。从栈顶弹出返回地址到 rip，跳回调用者(crt0 里的 __libc_start_main)。

	.cfi_endproc
# ^ 伪指令(CFI)：声明函数体到此结束，与 .cfi_startproc 配对。

.LFE0:
# ^ label function end 0：函数体结束标记(调试信息用)。

	.size	main, .-main
# ^ 伪指令：定义符号 main 的大小 = 当前位置(.) - main 的地址，
#   即整个函数的字节长度。"." 表示「当前地址计数器」。
#   影响符号表大小、gdb 的「进入/退出函数」判断、性能工具统计。

	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0"
# ^ 伪指令：把编译器版本字符串写入 .comment 段(验证/溯源用，如 `readelf -p .comment`)。

# ---------------------------------------------------------------------------
# 以下两个 note 段是链接器/加载器要读的「安全与平台属性」，与代码逻辑无关
# ---------------------------------------------------------------------------

	.section	.note.GNU-stack,"",@progbits
# ^ 伪指令：声明栈不可执行(NX)。注意第三个参数 "" 里没有 "x" 标志，
#   意思是这个段不可执行 —— 链接后 GNU_STACK 段就不会带执行权限，
#   防止把 shellcode 写到栈上再执行。默认 gcc 都会加这行。

	.section	.note.gnu.property,"a"
# ^ 伪指令：新建 .note.gnu.property 段，"a" = alloc(运行时需装入内存)。
#   这个段描述 CPU 特性需求，本例是 CET 的 IBT(间接分支跟踪)。

	.align 8
# ^ 伪指令：把当前地址按 8 字节对齐 —— 这是 ELF note 结构体的对齐要求。

	.long	1f - 0f
# ^ 数据：4 字节整数 = 标签 1 地址 - 标签 0 地址，即 note 的「名字长度」namesz。
#   1f 表示「向前找下一个标号 1」，b 表示向后。这里算出来是 4。

	.long	4f - 1f
# ^ 数据：4 字节整数 = 4 地址 - 1 地址，即 note 的「描述数据长度」descsz。

	.long	5
# ^ 数据：note 的类型 = 5 = NT_GNU_PROPERTY_TYPE_0(GNU 属性 note)。

0:
	.string	"GNU"
# ^ 数据：note 的名字，含结束符共 4 字节("GNU\0")，正好等于上面的 namesz。

1:
	.align 8
# ^ 伪指令：名字后面补齐到 8 字节边界，满足 ELF note 的对齐规则。

	.long	0xc0000002
# ^ 数据：属性类型 = GNU_PROPERTY_X86_FEATURE_1_AND，表示后面跟的是
#   「x86 特性位图」，链接器会把这些位取 AND 合并。

	.long	3f - 2f
# ^ 数据：属性的数据长度 datasz = 标签 3 - 标签 2 = 4，
#   即下面那个 0x3 占 4 字节。

2:
	.long	0x3
# ^ 数据：特性位图 = 0x3 = IBT(位0) | SHSTK(位1，影子栈)。
#   也就是：本目标文件要求运行时支持 CET 间接分支跟踪与影子栈。

3:
	.align 8
4:
# ^ 以上 2:/3:/4: 三个标号只是用来给 .long 算长度的占位标签，
#   本身不占空间(标号不生成数据)，所以它们后面的地址就是 note 的结束位置。
#
# 小结：整份文件可以分成三层
#   1. 段/符号声明  —— .text/.rodata/.globl/.type/.size/.ident
#   2. 函数实体      —— 序言(endbr64/push rbp/mov rsp,rbp) +
#                       调用(lea -> rdi -> call puts) +
#                       尾声(movl $0,%eax/pop rbp/ret)
#   3. 元数据        —— .cfi_*(栈回溯)、.note.*(NX 栈、CET 属性)
# 重新生成它：gcc -S printc.c -o printc.s
# 编译运行它：gcc printc.s -o printc_asm && ./printc_asm
