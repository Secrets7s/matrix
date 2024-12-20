# 记录开发中遇到的问题

## vscode 远程调试

系统中未添加 MMU 相关代码时，launch.js 文件中的内容：

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "GDB-QEMU-VIRT",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceRoot}/board/qemu/virt/build/matrix.elf",
            "cwd": "${workspaceRoot}",
            "stopAtEntry": true,
            "linux": {
                "MIMode": "gdb",
                "miDebuggerPath": "aarch64-none-linux-gnu-gdb",
                "miDebuggerServerAddress": ":1234"
            }
        }
    ]
}
```

系统中添加 MMU 相关代码时，launch.js 文件中的内容：

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "GDB-QEMU-VIRT",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceRoot}/board/qemu/virt/build/matrix.elf",
            "cwd": "${workspaceRoot}",
            "stopAtEntry": true,
            "linux": {
                "MIMode": "gdb",
                "miDebuggerPath": "aarch64-none-linux-gnu-gdb",
                "miDebuggerServerAddress": ":1234",
                "setupCommands": [
                    {"text": "add-symbol-file ${workspaceRoot}/board/qemu/virt/build/matrix.elf 0x40080000"}
                ]
            }
        }
    ]
}
```

> 添加了 MMU 代码后，链接脚本的地址为 `0xffff000040080000`，因此 GDB 加载 matrix.elf 后符号是放在 `0xffff000040080000` 地址处的，而实际上 matrix.bin 的代码是放在 `0x40080000` 处的，因此为了使 GDB 能够调试开启 MMU 之前的代码，需要使用 `add-symbol-file`  命令将 matrix.elf 的符号在 `0x40080000` 处也加载一份。
>
> 在 vscode 中，通过 `setupCommands` 命令可以添加 GDB 运行以后执行的命令。

## console 的汇编代码中使用 Q 寄存器导致同步终止异常

这个问题在很早之前就遇到过（rt-smart），解决方案是在编译器后面添加 `-march=armv8-a+nofp+nosimd` 选项。

aarch64的GNU编译器在翻译浮点运算的代码默认会生成运行在SIMD浮点模块上的汇编指令，此外，编译器可能为了提高系统的性能，也会生成SIMD指令，这是使用硬件的方式来处理浮点运行，当然编译器可以软件模拟浮点运行，只不过生成的代码会比较消耗硬件性能。

对于GNU编译器，可以使用nosimd参数告诉编译器使用软件模拟的方式来处理浮点运算，给编译器如上参数，强制编译器不使用SIMD，这样在生成的代码中就不会使用 Q 寄存器了。

## 获取 virt 板的设备树

我已经知道 virt 板所使用的设备了，但是这些通用设备的基地址信息都没有，我们可以通过设备树获得。

在 [qemu-virt](https://qemu-project.gitlab.io/qemu/system/arm/virt.html) 官方文档中提到：

```
The virt board automatically generates a device tree blob (“dtb”) which it passes to the guest. This provides information about the addresses, interrupt lines and other configuration of the various devices in the system. Guest code can rely on and hard-code the following addresses.

- For guests using the Linux kernel boot protocol (this means any non-ELF file passed to the QEMU -kernel option) the address of the DTB is passed in a register (r2 for 32-bit guests, or x0 for 64-bit guests);
- For guests booting as “bare-metal” (any other kind of boot), the DTB is at the start of RAM (0x4000_0000);
```

也就是说，qemu-virt 裸机在启动时，会将设备树传递给 guest，它会存放到 0x4000_0000 地址处，我本来想启动 virt 后，从 0x4000_0000 地址将设备树抠出来的，但是 qemu 贴心的为我们提供了 dump 设备树的命令：

```shell
# 将 virt 的 dtb 文件 dump 到当前文件夹中
qemu-system-aarch64 -M virt,dumpdtb=./virt.dtb
# 将 dtb 反编译成 dts
dtc -I dtb -O dts ./virt.dtb > ./virt.dts
# 上面的 dtc 可以从 linux 源码中的 script 文件夹中获取，如：/home/elvis/field/gitee-elvis/linux/linux-5.17.3/scripts/dtc/dtc
```

从设备树中，我们可以得知 PL011 UART 的基地址为 `0x9000000`：

```
pl011@9000000 {
    clock-names = "uartclk\0apb_pclk";
    clocks = <0x8000 0x8000>;
    interrupts = <0x00 0x01 0x04>;
    reg = <0x00 0x9000000 0x00 0x1000>;
    compatible = "arm,pl011\0arm,primecell";
};
```

注意：不同的配置会影响 qemu 的设备树生成，如：

```shell
qemu-system-riscv64 -M virt -smp 4

# 该命令中的 -smp 4 会生成 4 核的 CPU，这样一来生成的设备树中也就有 4 个 CPU信息
```

此外，qemu-system-riscv64 -M virt 默认使用 GICv2，此时生成的设备树中显示的是 GICv2 的相关信息，当我们将其改为 GICv3 时，设备树中的信息也会跟着改变

```
qemu-system-aarch64 -M virt,gic-version=3,dumpdtb=./virt.dtb -cpu cortex-a53
${dtcpath}/dtc -I dtb -O dts ./virt.dtb > ./virt.dts

设备树信息：

intc@8000000 {
    phandle = <0x8002>;
    reg = <0x00 0x8000000 0x00 0x10000 0x00 0x80a0000 0x00 0xf60000>;
    #redistributor-regions = <0x01>;
    compatible = "arm,gic-v3";
    ranges;
    #size-cells = <0x02>;
    #address-cells = <0x02>;
    interrupt-controller;
    #interrupt-cells = <0x03>;
    its@8080000 {
        phandle = <0x8003>;
        reg = <0x00 0x8080000 0x00 0x20000>;
        msi-controller;
        compatible = "arm,gic-v3-its";
    };
};
```

## 自动初始化

自动初始化的原理是将变量放入到节中（该节中只存在这一个变量），然后按照节名进行排序：

```C
#define SYMBOL_CLUSTER ".symbol"
#define SYMBOL_EXPORT(symbol, level)    \
            __attribute((section(SYMBOL_CLUSTER"_"#level))) static mx_void_pt symbol##_##level = symbol;
```

假设调用此宏 SYMBOL_EXPORT(test, 1)，生成的结果如下：

```C
void test () { /* code ... */ }
__attribute((section(".symbol_1"))) static mx_void_pt test_1 = test;
```

链接脚本关于自动初始化的内容如下：

```
.symbol :
{
    . = ALIGN(8);
    symbol_start = .;
    KEEP(*(SORT_BY_NAME(.symbol_*)));
    symbol_end = .;
} > RAM_CODE
```

可以看到，链接脚本是对 `.symbol_*` 节名称进行排序（升序），并且最终将代码中所有的  `.symbol_*`  节合并到  `.symbol` 节中。

在链接脚本中只能对代码中的节进行排序，不能对符号进行排序（理论上节中的数据只能有符号构成，为什么不能对节中的符号进行排序？）。

> 备注：上面的这段链接脚本要放在 .text 节后面 .data 节前面，当然也可以将 `.symbol_*` 合并到 .text 节，这都无所谓，但是不能放在 .data 节后面，否则会破坏堆内存的连续性。

## 宏不展开的问题

有时候使用 ## 或 # 会遇到宏不展开的情况，测试的解决方法很简单，就是往外嵌套一层：

```C
#define A(a, b) a##b

#define NOTE hello
#define NAME lisi

A(NOTE, NAME);  // 结果可能是（未测试过）：NOTENAME 而不是 hellolisi
```

往外套一层，结果如下：

```C
#define NEST(a, b) A(a, b)
```
这样调用 NEST 时就会将宏展开，再传递给 A。

linux 下有个 __stringify 宏就是为了解决这个问题的。

## 线程启动为什么设计成有线程运行时才进行调度

当已经有线程进行运行，说明 boot.c 中的 mxboot 函数已经成功进行第一个线程调度，否则在 mxboot 初始化阶段调用 mx_thread_start 函数直接切走了，其他的初始化工作还咋做。

这个设计还有优化的空间。

## ARMv8 中为什么 mx_thread_switch 中需要使用 eret 进行线程切换

在本操作系统刚开始设计的时候，在 mx_thread_switch 函数中，使用功的是 ret 进行线程切换的，实现思路是将目标线程的上下文保存到寄存器中后，再将 x30(lr) 放入目标线程被中断的地方，执行 ret 即可直接调度到对应线程，这一切看上去是那么的美好，但是当引入在中断中进行调度的功能时，这种稳定的现象就被打破了，原因是在非中断环境下进行线程切换，是自己调用 mx_thread_switch 函数，在调用之前，肯定会先保存 x30 的，这样在恢复该线程的上下文时，x30 对它是没有意义的，因此我们可以使用 x30，将原线程被中断的地址放入其中并执行 ret 返回到断电继续执行。

但是，当一个线程是被中断打断的，并且在中断中进行了任务调度，那么这个线程的 x30 我们就不能乱用了（线程中进行了函数调用），在线程恢复时我们必须将 x30 原封不动的还原，因此只能使用 elr 进行返回。

总结：当只有非中断环境下的线程调度时（线程自己主动让出，也就是调用了 mx_thread_schedule）线程恢复使用 ret 完全没有问题，但当引入中断调度，就必须考虑线程在被中断打断时，它是一点准备都没有的，因此不能破坏它的任何上下文环境。

这也是 armv8 栈的 break-point 设计的由来。

## 初始值为0的全局变量会被放到.bss节

之前常说在代码中被初始化的全局变量会放到.data节，未初始化的全局变量会放到.bss节，但是有一种特殊情况是，当全局变量被初始化为0时，也会被放到.bss节中。

也就是说，如果系统启动时如果不初始化.bss节中的每个元素为0的话，程序可能会出错。

## ARMv8 在进入中断后，会自动将 CPU 全局中断关闭

进入中断后，会自动将 DAIF 所有位置 1，即关闭所有全局中断，这样设计是合理的，否则进中断后，又来中断了，我们都来不及去保存。

## ARMv8 中的原子操作相关的坑

在 ARMv8 中，不支持原子操作指令 `CAS`, `SWP` 等，但是在 ARMv8.1 中支持！可以通过修改编译选项 -march 让编译器支持编译这些指令：

```
-march=armv8.1-a
或
-march=armv8-a+lse
```

> 在 `Arm Architecture Reference Manual Armv8, for Armv8-A architecture profile` 文档的第 `A2.4.1` 小节，描述了 ARMv8.1 的新特性。

上面这个操作只是修改了编译器选项，生成了 ARMv8.1 的机器代码，如果要放到 QEMU 上运行的话，需要 QEMU 指定的 CPU 架构是 ARMv8.1 的，而像 Cortex-A53/57/72 这些 CPU 的架构都是 ARMv8 的，不支持原子操作指令，经过我的摸索，发现有个 `max` 的 CPU 支持，我则把 QEMU 的 CPU 改成了 max：

```
qemu-system-aarch64 -cpu max
```

## 不能在 IDLE 线程中使用 mx_thread_sleep 或者任何使其让出的函数

IDLE 是系统中的兜底线程，它是不能被让出的，因为没人来接盘，因此在 IDLE 中使用带有让出属性的线程函数是没有作用的。

## 将地址为 0xffff00004xxxxxxx 中断向量表存入 VBAR 中竟然可以工作

在不开启 MMU 的情况下，将地址为 0xffff00004xxxxxxx 的中断向量表存入 VBAR 寄存器中，在发生异常的情况下，PC 可以跳转到对应的错误处理函数中运行。

讲道理 VBAR 中存放的是一个非法地址（虚拟地址），之所以在发生异常时可以正常跳转，可能是因为 ARM 内核使用了 b 跳转指令进行了跳转，由于 b 指令是相对跳转，因此会将 VBAR 寄存器中的值与发生异常的指令的地址相减（两个虚拟地址相减），得到偏移，然后使用 PC 寄存器中的值（0x4xxxxxxx），加上/减去这个偏移地址，得到最后的跳转地址。

以上运行结果是在 QEMU 中运行得出的，上面的猜想是没有经过实际验证的。

> 备注：由于 b 指令的跳转是由范围的，如 b.cond 这种带条件的 b 指令的跳转范围为 +/- 1MB，而不带条件的 b 指令它的跳转范围为 +/- 128MB。ARM 内核肯定使用的是不带条件的 b 指令跳转，因为发生异常时没有任何条件可言。

## GDB 调试虚拟地址程序

当前的开发阶段是像 matrix 操作系统中添加 MMU 功能，但是在程序启动过程出了点问题，在调试过程中，遇到了一些坑，在这里记录一下：

已知为了将程序编译到虚拟地址 0xffff000040080000，我在连接脚本中做了如下修改：

```
ENTRY(__start)
_stack_base = 0xffff000040100000 + 512K + 512K;

MEMORY
{
    RAM_CODE(rx)    : ORIGIN = 0xffff000040080000, LENGTH = 0x80000 /* qemu-virt 代码加载地址为 0x40080000 */
    RAM_RW(rw)      : ORIGIN = 0xffff000040100000, LENGTH = 512K
}
```

那么 GDB 加载 elf 后，程序中所有的符号地址都是从 0xffff000040080000 开始的，而由于 qemu-virt 的启动地址为 0x40080000，因此我们需要将这个虚拟地址的程序加载到 0x40080000 处，这样程序才能正常启动（前提是启动代码中没有绝对地址跳转）。

问题就处在 GDB 中加载的符号都是虚拟地址，与 QEMU 中的实际地址不符，这就造成了 GDB 与 QEMU 调试时代码位置对不上的问题，顾调试过程中无法查看源代码（这个问题应该只会出现在启动代码上，因此当启动 MMU 后虚拟地址便成了有效的地址了）。

为了解决上述启动代码调试的问题，我们需要告诉 GDB 被调试程序的符号位置从 0x40080000 处，可以通过 `add-symbol-file` 命令告诉 GDB 符号的位置：

```shell
# 指令格式：add-symbol-file <elf 程序> <加载地址>
add-symbol-file matrix.elf 0x40080000
```

完事之后，我们可以通过 `info files` 命令查看结果，`add-symbol-file` 执行前后，GDB 中的符号结果如下：

```shell
# 执行 add-symbol-file 命令之前，执行 info files 命令：
(gdb) info files
Symbols from "/home/elvis/field/gitee-elvis/temp/matrix/board/qemu/virt/build/matrix.elf".
Local exec file:
        `/matrix/board/qemu/virt/build/matrix.elf', file type elf64-littleaarch64.
        Entry point: 0xffff000040080000
        0xffff000040080000 - 0xffff00004008b516 is .text
        0xffff00004008b518 - 0xffff00004008b650 is AArch64_GenericTimer
        0xffff00004008b650 - 0xffff00004008d398 is .eh_frame
        0xffff00004008d398 - 0xffff00004008d3c0 is .mxboardinit
        0xffff00004008d3c0 - 0xffff00004008d3d0 is .mxappinit
        0xffff00004008d3d0 - 0xffff00004008d3e8 is .terminal
        0xffff000040100000 - 0xffff0000401001e8 is .data
        0xffff0000401001e8 - 0xffff000040110c88 is .bss

# 执行 add-symbol-file 命令之后，执行 info files 命令：
(gdb) info files
Symbols from "/home/elvis/field/gitee-elvis/temp/matrix/board/qemu/virt/build/matrix.elf".
Local exec file:
        `matrix/board/qemu/virt/build/matrix.elf', file type elf64-littleaarch64.
        Entry point: 0xffff000040080000
        0xffff000040080000 - 0xffff00004008b516 is .text
        0xffff00004008b518 - 0xffff00004008b650 is AArch64_GenericTimer
        0xffff00004008b650 - 0xffff00004008d398 is .eh_frame
        0xffff00004008d398 - 0xffff00004008d3c0 is .mxboardinit
        0xffff00004008d3c0 - 0xffff00004008d3d0 is .mxappinit
        0xffff00004008d3d0 - 0xffff00004008d3e8 is .terminal
        0xffff000040100000 - 0xffff0000401001e8 is .data
        0xffff0000401001e8 - 0xffff000040110c88 is .bss
`       0x0000000040080000 - 0x000000004008b516 is .text		# 这一条是关键
        0xffff00004008b518 - 0xffff00004008b650 is AArch64_GenericTimer
        0xffff00004008b650 - 0xffff00004008d398 is .eh_frame
        0xffff00004008d398 - 0xffff00004008d3c0 is .mxboardinit
        0xffff00004008d3c0 - 0xffff00004008d3d0 is .mxappinit
        0xffff00004008d3d0 - 0xffff00004008d3e8 is .terminal
        0xffff000040100000 - 0xffff0000401001e8 is .data
        0xffff0000401001e8 - 0xffff000040110c88 is .bss
```

> 备注：至于为什么只有 .text 节被弄个到了 `0x0000000040080000` 我也不是很清楚，具体没有研究过。

调试完整步骤如下：

```shell
# 1. cd 到编译目录下（build），并启动 gdb
aarch64-none-linux-gnu-gdb matrix.elf
# 2. 执行 add-symbol-file 命令，将符号信息在低地址加载一份
add-symbol-file matrix.elf 0x40080000
# 3. 设置断点，gdb
b __start   # 如果是调用函数，则需要使用 s 步入调试命令
# 4. 连接 gdb-server，ip不填，端口默认为 1234
target remote :1234
# 5. 运行程序
c
```

## ADR 指令超出跳转范围 +/- 1MB 报错

报错代码：

```assembly
# 链接脚本中的 _stack_base 符号
_stack_base = 0xffff000040100000 + 512K + 512K;
# 报错代码
adr x0, _stack_base		# 代码地址：0xffff00004008000c
```

报错内容如下：

```
board/qemu/virt/build/arch/armv8/start.o: in function `__start':
/home/elvis/field/gitee-elvis/temp/matrix/arch/armv8/start.S:10:(.text.entrypoint+0xc): relocation truncated to fit: R_AARCH64_ADR_PREL_LO21 against symbol `_stack_base' defined in *ABS* section in board/qemu/virt/build/matrix.elf
```

> 备注：ABS section 是指那些没有被引用的节，_stack_base 在代码中没有被调用过。

符号 _stack_base 的值为 0xffff000040200000，而 adr 指令的地址为 0xffff00004008000c，这两个地址之间的偏移超过了 1MB，因此 adr 指令无法工作。

> ARM 官方文档对 ADR 的使用说明：Is the program label whose address is to be calculated. Its offset from the address of this instruction, in the range +/-1MB, is encoded in "immhi:immlo".

解决方法：

1. 在链接脚本中将 _stack_base 的值修改为相对于 adr 指令地址的偏移小于 1MB；
2. 在启动时临时使用一个栈地址，等操作系统完全启动后设置新的栈地址，qemu-virt 的代码地址之所以设置为 0x40080000，这 `0x40000000 ~ 0x40080000` 可能就是为了给我们当作栈地址使用的。

## 普通变量、汇编标号、链接脚本符号的地址

在 ARMv8 架构中，无论是普通的 C 语言变量，还是汇编中的标号，甚至在链接脚本中定义的符号，其地址都会随着 PC 值的变化而变化，虽然这些符号都受链接脚本控制被固定到指定的位置，但是假设程序被加载到非预期位置，且程序中的代码都是位置无关码，则符号的位置会随着 PC 指针的变化而变化，底层原理是由于汇编代码采用了 ADR 指令。

```shell
# 链接脚本中的部分内容，定义 _stack_base 符号的地址为 0xffff00000020000
_stack_base = 0xffff000000100000 + 512K + 512K;
# 在 C 代码中使用 _stack_base 符号
mx_usize_t system_space = (mx_usize_t)&_stack_base;
# C 代码实际生成的汇编代码如下：
adrp	x0, ffff000000200000 <_stack_base>
```

从上面的示例中我们可以看到，C 语言实际生成的汇编代码使用的是 ADRP 指令，这是一个相对地址指令，它的计算公式如下：

```
x0 = 当前指令实际位置 - 0xffff000000200000 + PC 值
```

由于这段 C 代码是 Matrix 系统的启动代码，并且位于 MMU 开启之前，因此它运行的地址环境是物理地址环境，因此 system_space 变量的值是一个物理地址而不是 0xffff000000200000。

与之类似的，普通变量、汇编标号都是一样的，读取他们的位置信息都会与 PC 值相关，即与程序实际运行的物理地址环境有关系。

> ARM 这样设计的目的就是为了让大部分指令都是与位置无关的。

## 程序启动时遇到一个奇怪的问题

在重新规划 Matrix 操作系统的内存结构时，在链接脚本无意将程序的起始地址写为 0xffff000000000000，而按照我对操作系统虚拟地址的规划，起始地址应该为 0xffff000000080000 才对，这样才能与 0x40080000 对的上，而 0xffff000000000000 是与 0x40000000 对应的。

理论上这样的错误对于启动代码（构建 L0 页表及之前）是没有影响的，因为启动代码都是位置无关码，他们的运行与加载的位置没有关系。

但实际上的运行结果是有错误的，具体错误原因我没有找到，可能是因为构建 L0 页表时对地址的写入造成的错误，因为我是将 0xffff000000000000映射到 0x40080000，而我 L0 页表是放在物理地址 0x4000000 ~ 0x40080000 之间的。

如果不是上面分析的问题，那可能是由于 QEMU 造成的。具体等我有时间再好好地分析一下。

## GCC 一些节的作用

.**comment**

该节由 GCC 自动生成，其中保存了 GCC 编译器的版本信息（一段字符串）。

```shell
elvis@matrix:~/temporary/elf/elfloader$ readelf -x '.comment' a.out

Hex dump of section '.comment':
  0x00000000 00474343 3a202847 4e552054 6f6f6c63 .GCC: (GNU Toolc
  0x00000010 6861696e 20666f72 20746865 20412d70 hain for the A-p
  0x00000020 726f6669 6c652041 72636869 74656374 rofile Architect
  0x00000030 75726520 31302e33 2d323032 312e3037 ure 10.3-2021.07
  0x00000040 20286172 6d2d3130 2e323929 29203130  (arm-10.29)) 10
  0x00000050 2e332e31 20323032 31303632 3100     .3.1 20210621.
```

通过以下命令禁止 GCC 编译器生成 .comment 节：

```shell
gcc -Wl,--no-comment -o a.out source.c
# 其中 -wl 是告诉 GCC 将后面的参数 --no-comment 传递给链接器（LD）
```

**.note.GNU-stack**

该节用于标记 ELF 文件是否允许 `可执行栈（executable stack）` ，即代码是否可以存在于栈空间中，此节是一个空节（只有节头），如果该节存在则表示不允许可执行栈。

我们在函数内定义一个函数，其实就是利用了可执行栈技术，inner 函数的代码存在于 outter 函数的栈空间中。现在的操作系统一般禁用可执行栈功能，以防止被攻击者利用。

**.debug_frame 和 .eh_frame**

.debug_frame 与 .eh_frame 都是为调试定义的信息节，前者是由 [DWARF](http://dwarfstd.org/doc/DWARF4.pdf) 制定，后者是由 [LSB](https://refspecs.linuxfoundation.org/LSB_5.0.0/LSB-Core-generic/LSB-Core-generic/ehframechpt.html) 制定。他们的主要目的是帮助调试器（如 GDB）获取函数调用后的栈回溯信息，产生堆栈图。

以 .debug_frame 为例，编译器在进行函数调用时会利用 FP(X29) 寄存器（X86 平台是 ebp 寄存器）保存调用者的 SP 寄存器值，同时也会在 .debug_frame 中产生一条记录，存储当前调用对应的通用寄存器的值。这种方式不会产生任何性能损失，因为 .debug_frame 只会被 GDB 解析，并不会被程序加载。.eh_frame 的功能与此类似但可以保存源代码信息。

- .debug_frame 的主要作用是：不仅可以恢复 SP 寄存器链，还可以恢复每个链节点的<u>通用寄存器</u>的信息；
- .eh_frame 的主要作用是：拥有 .debug_frame 的功能，同时还能恢复源代码信息。

## 静态、动态重定位

静态重定位和动态重定位是针对不同的 elf 文件进行的：

- 静态重定位：针对可重定位文件（.o），静态链接器（ld）的工作之一，用引用符号的地址去修复使用该符号的指令；
- 动态重定位：针对共享目标文件（.so），动态链接器的工作之一，用引用符号的地址去修复 GOT 表；

无论是静态重定位还是动态重定位，本质上都是根据重定位表对代码进行修复。使用以下代码作为 app 示例进行说明：

```c
static long a = 10;
static long b = 20;
static long c = 1;
static long total;
typedef void (*print) (const char *fmt, ...);
extern void consoleline (const char *fmt, ...);
void main ()
{
    print log = (print)0x4008633c;
    log("a=%d, b=%d, c=%d", a, b, c);
    if (a)
    {
        total = a;
    }
    if (b)
    {
        total = b;
    }
    if (c)
    {
        total = c;
    }
    consoleline("hello there, totle=%d", total);
}
```

**静态重定位**

以 gcc 编译器为例，可以使用以下命令编译生成重定位文件：

```shell
aarch64-none-linux-gnu-gcc -r -T link.lds -o kapp.elf main.c
```

参数 `-r` 是用于传递给链接器，生成重定位文件（.o），重定位文件也可以指定链接脚本，链接器会<u>初步</u>将 elf 编译到对应的地址，但是代码中所有引用全局变量的地方，都不会进行计算。以读取变量 a 的代码为例：

```shell
Disassembly of section .text:
0000000000040000 <main>:
    ...
   40014:	90000000 	adrp x0, 40128 <a> # 计算变量a离该跳指令的距离在第n个4k页中（0x40128 & ~0xfff)
   40018:	91000000 	add	x0, x0, #0x0   # 变量a在第n个4k也中的偏移，add的立即数正好是2^12=4k，因此这里 adrp和add形成一个组合
   4001c:	f9400001 	ldr	x1, [x0]

Disassembly of section .data:
0000000000040128 <a>:
   40128:	0000000a 	udf	#10
   4012c:	00000000 	udf	#0
    ...

Disassembly of section .bss:
0000000000040140 <total>:
	...
```

我们看到第 4 行的 adrp 指令和第 5 行的 add 指令的立即数部分都是 0（虽然 adrp 指令修复后依旧是 0），这就是重定位文件，所有对全局变量引用的地方，都不会被计算，只有生成可执行文件时才会被计算，当然我们也无所谓连接器是否计算，因为我们会将 elf 加载到其他的地址，因此还是需要对这些地方进行定位修复，修复方法是根据重定位表进行：

```shell
Relocation section '.rela.text' at offset 0x358 contains 31 entries:
  Offset          Info           Type           Sym. Value      Sym. Name + Addend
000000000014  0002:00000113 R_AARCH64_ADR_PRE 0000000000000000 .data + 0
000000000018  0002:00000115 R_AARCH64_ADD_ABS 0000000000000000 .data + 0
     ...
```

重定位表的 Info 列是由 2 部分组成，符号下标和重定位类型，如行 3 中符号下标为 0002，意思是 .rela.text 节的 sh_link 字段值指定的节中的第 2 个条目，因此我们需要看一下节头表：

```shell
Section Headers:
  [Nr] Name         Type       Address           Offset    Size              EntSize          Flags  Link  Info  Align
  [ 0]              NULL       0000000000000000  00000000  0000000000000000  0000000000000000           0     0     0
  [ 1] .text        PROGBITS   0000000000040000  00000040  0000000000000126  0000000000000000  AX       0     0     8
  [ 2] .rela.text   RELA       0000000000000000  00000358  00000000000002e8  0000000000000018   I       5     1     8
  [ 3] .data        PROGBITS   0000000000040128  00000168  0000000000000018  0000000000000000  WA       0     0     8
  [ 4] .bss         NOBITS     0000000000040140  00000180  0000000000000008  0000000000000000  WA       0     0     8
  [ 5] .symtab      SYMTAB     0000000000000000  00000180  0000000000000198  0000000000000018           6    13     8
  [ 6] .strtab      STRTAB     0000000000000000  00000318  000000000000003d  0000000000000000           0     0     1
  [ 7] .shstrtab    STRTAB     0000000000000000  00000640  0000000000000031  0000000000000000           0     0     1
```

在第 5 行就是 .rela.text 的节头，其中 Link 列的值为 5 表示 .rela.text 节所引用的符号表为 .symtab ，那我们看一下 .symtab 的第 0002 项是什么：

```shell
Symbol table '.symtab' contains 17 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND 
     1: 0000000000000000     0 SECTION LOCAL  DEFAULT    1 .text
     2: 0000000000000000     0 SECTION LOCAL  DEFAULT    3 .data
     3: 0000000000000000     0 SECTION LOCAL  DEFAULT    4 .bss
     ...
```

可以看到 0002 对应的符号是 .data ，什么？.data 有不是一个变量，为什么要修复它？其实确定是什么符号我们还要关注一个偏移量（Addend），而重定位项中的 `.data + 0` 这个 0 就表示偏移量（即重定位项中的 Addend），那么这就表示引用的符号位于 .data 符号地址的 0 偏移处，我们知道 .data 节是保存全局变量的，那我们看看 0 偏移处是什么变量：

```shell
Disassembly of section .data:
0000000000040128 <a>:
   40128:	0000000a 	udf	#10
   4012c:	00000000 	udf	#0
    ...
```

没错就是变量 a，好的至此我们已经找到了代码引用的变量地址，如果 .data 节没有被加载到内存的 0x40128 处，则引用全局变量的代码需要被修复，那这个代码在什么地方呢？我们则需要看重定位表的 Offset ，它指定了需要修复的地址在关联节中的偏移，这个关联节则需要看 .rela.text 节的 sh_info 字段，由上面的节表可以看到 .rela.text 的 Info 值为 1，则表示需要修复的节为 .text ，在重定位项中的 Offset 为 0x000000000014，那么实际的待修复地址为 .text(0x40000) + 0x000000000014 = 0x40014，当然如果 .text 节被加载的地址不是 0x40000 则用被加载的地址加上 0x000000000014 这个偏移就可以了。

```shell
Relocation section '.rela.text' at offset 0x358 contains 31 entries:
  Offset          Info           Type           Sym. Value      Sym. Name + Addend
000000000014  0002:00000113 R_AARCH64_ADR_PRE 0000000000000000 .data + 0
000000000018  0002:00000115 R_AARCH64_ADD_ABS 0000000000000000 .data + 0
     ...
# 重定位表 (重复复制上面的内容，方便阅读)
```

现在已经知道需要修复的地址（指令）和待修复指令所引用的符号了，那么接下来就是需要知道以何种方式去修复它，因此我们需要关注重定位项中的 Info 字段的另一部分：“重定位类型”，第 3 行显示重定位类型为 0x113，这里需要注意，不同的架构的重定位类型是不一样的，例如 x86 和 arm 对 0x113 的解释是不一样的，这就需要祭出架构相关的 abi 文档了，它里面详细描述了重定位类型以及对应的修复方法（[aaelf64.pdf](https://github.com/ARM-software/abi-aa/blob/main/legacy-documents/aaelf64/ihi0056_G/IHI0056G_2020Q2_aaelf64.pdf)）：

![image-20240919150828578](figures/questions/image-20240919150828578.png)

以 0x115 为例，它的修复方法是将引用的符号地址（S + A = .data + 0）的 bit[11:0] 写入到 add 指令的立即数部分，好吧我们还得去看 add 指令的立即数部分。

![image-20240926173519882](figures/questions/image-20240926173519882.png)

可以看到 add 指令的立即数部分是 bit[21:10]，因此我们就是要将重定位后的 a 变量的地址的 bit[11:0] 写入到待修复指令的 bit[21:10] 即可。这就是修复的全过程，看上去复杂，其实一点都不简单，啊不，其实也挺简单的。

静态重定位的不好在于它是玩玩全全要实现链接器的重定位功能，重定位类型多的可怕，那有没有一种与架构无关的重定位方法呢？有的那就是动态重定位。

**动态重定位**

以 gcc 编译器为例，可以使用以下命令编译生成共享目标文件：

```shell
aarch64-none-linux-gnu-gcc -nostdlib -fPIC -shared -T link.lds -o kapp.elf main.c
```

其中 -nostdlib 表示不链接标准库，-fPIC 表示生成位置无关码。以这种方式编译出来的代码，程序内的已知符号的引用都是使用相对跳转，链接器自己生成中间跳转表，因此这段代码加载到内存中的任何位置都能运行，不需要对引用已知符号的地方进行修复。

但是对于未知符号的引用（如 OS 内部的符号）则需要修复，但修复方式有所不同，我们知道动态链接的方式与静态链接有很大的不同，动态链接可以做到与架构无关，因为所有的架构都使用 .got 的方式进行外部符号引用，.got 其实就是一张外部符号地址表，里面记录了所有引用的外部符号的地址，程序内部引用外部符号，也是先加载 .got 对应的项，因此我们只需要将重定位后的外部符号地址，填写到 .got 中对应的位置即可。

与静态链接一样，还是使用重定位表进行修复，只不过这次修复的目标不再是指令，而是 .got 表项，因此我们修复时也不需要什么是 .got 表，直接按照静态链接的方式，将新的外部符号地址填写到待修复的地方即可，简单粗暴。

## 告诉编译器已知符号的地址

我们编写的 app 是如何引用 matrix 系统中的符号的？不同的编译器有不同的方法。

**gcc**

gcc 编译器可以使用 `--defsym=symbol=expression` 选项告诉链接器已知符号的地址，例如告诉链接器 consoleline 符号地址为 0x4008624c：

```shell
aarch64-none-linux-gnu-gcc -r -T link.lds -Wl,--defsym,consoleline=0x4008624c -o kapp.elf main.c
```

也可以在链接脚本中指定符号的地址：

```shell
consoleline = 0x000000004008624c; # 告诉链接器 consoleline 的符号地址
ENTRY(main)
SECTIONS
{
    ...
}
```

**arm compiler 6**

arm linker 链接器可以使用 `--symdefs=filename` 选项指定一个文件，该文件中保存了所有外部符号的地址信息。==这个我还没有实验过==。

## 弱函数奇葩问题

弱函数 `mx_thread_schedule()` 中调用了 `mx_thread_switch()` 函数，逻辑代码：

```c
mx_weak void mx_thread_schedule ()
{
    mx_thread_switch();
}
```

此时在 `board/xxx/board.c` 中定义同名函数 `mx_thread_schedule ()` 来覆盖上面的弱函数：

```c
void mx_thread_schedule ()
{
    /* 这里不调用 mx_thread_switch() */
}
```

至此如我我们在系统中不定义 `mx_thread_switch()` 函数则链接会报错 `mx_thread_switch not defined` ，这应该是编译器的一个小问题，理论上在链接阶段已经能够确定 `mx_thread_switch()` 函数未被使用，但是需要定义它，且在 `O0` 优化模式下，`mx_thread_switch()` 函数会被编译到目标文件中。

针对这个问题，我目前的解决方案是定义一个弱函数 `mx_thread_switch()` 。

# Cortex-M4 移植记录

本小节主要记录 Matrix 操作系统代码移植 Cortex-M4 过程中遇到的一些问题。

## Cortex-M4 这种哈佛架构的特点

- code/.rodata 都是放在 flash 中的，因为 cpu 较慢因此 flash 的读写速度不会影响它运行速度；
- .data (RW) 比较特殊，它的数据会放在 flash 中，cpu 启动后由我们手动将 .data 的数据从 flash 搬运到 ROM 中，因此我们需要在链接脚本中指定 .data 的 `链接地址(执行)` 和 `存储地址` ，启动后我们先要将 RW 从 `存储地址` 搬运到 `链接地址` 中。

## AC6 的 -first 警告

Keil 默认是不使用 scatter 链接脚本文件的，所有需要的链接参数都是通过链接器选项传递过去的，但是我自己需要指定 scatter 文件，指定之后编译会有警告：

```htaccess
Warning: L6340W: options first and last are ignored for link type of scattered
```

我链接脚本如下：

```
LR_IROM1 0x08000000 0x00200000  {       ; load region size_region
    ER_IROM1 0x08000000 0x00200000  {   ; load address = execution address
        *.o (RESET, +First)
        ; *(InRoot$Sections)
        .ANY (+RO)
        .ANY (+XO)
    }
    mxboardinit +0 {
        *(mxboardinit_*, +RO)
    }
    RW_IRAM2 0x24000000 0x00080000  {   ; RW data
        .ANY (+RW +ZI)
    }
}
```

在链接脚本中我已经指定了 `+First` 属性，因此如果还在 Keil 的 Linker (Misc controls) 中设置 -first=__start 那么就会导致以上这个警告。

## stack 被当作 .bss 给清零

我清理 .bss 的代码如下：

```c
void clean_bss_section ()
{
    extern mx_addr_t Image$$RW_IRAM1$$ZI$$Base;
    extern mx_addr_t Image$$RW_IRAM1$$ZI$$Limit;
    for (mx_uint8_pt next = (mx_uint8_pt)&Image$$RW_IRAM1$$ZI$$Base; next < (mx_uint8_pt)&Image$$RW_IRAM1$$ZI$$Limit; next++)
    {
        *next = 0;
    }
}
```

其中 `Image$$RW_IRAM1$$ZI$$Base` 和 `Image$$RW_IRAM1$$ZI$$Limit`  分别保存了 .bss (ZI)  的起始地址和结束地址，那么问题就显而易见了，我的 stack 被归档到 ZI 中去了，栈的定义如下：

```c
// start.S 文件中
_stack_size EQU 4096
                AREA    STACK, NOINIT, READWRITE, ALIGN=3    // 去掉 NOINIT 即可
                SPACE   _stack_size
_stack_base
```

这里问题的关键就在于 `NOINIT` 属性，它就是标识此段内容要放到 ZI 中，因此将其去掉即可。

## .data(RW) 节的复制的问题

在 `哈弗架构` 的处理器中，程序装在的地址是在 flash 上面的，然而程序用像 .data 这样需要高频读写的区域显然不能在 flash 上进行，因此需要将其复制到 RAM 中（链接脚本中 load region != execution region，因此可以复制），但是从编译生成的 .map 文件中可以看出，.data 的 load region 中的数据并不对：

```shell
# board\stm32\f4\core\mdk\Listings\matrix.map
Execution Region RW_IRAM1 (Exec base: 0x20000000, Load base: 0x08004588, Size: 0x00008080, Max: 0x00020000, ABSOLUTE, COMPRESSED[0x00000068])

    Exec Addr    Load Addr    Size         Type   Attr      Idx    E Section Name        Object

    0x20000000   COMPRESSED   0x00000008   Data   RW          489    .data.console_info  console.o
    0x20000008   COMPRESSED   0x0000000c   Data   RW          439    .data.ops           terminal.o
    0x20000014   COMPRESSED   0x00000014   Data   RW         1059    .data.ops           dev_usart.o
    0x20000028   COMPRESSED   0x00000028   Data   RW          391    .data.shstyle       shstyle_default.o
    0x20000050   COMPRESSED   0x00001000   Data   RW           37    STACK               start.o
    0x20001050        -       0x00000060   Zero   RW         1098    .bss                c_w.l(libspace.o)
    0x200010b0        -       0x00000004   Zero   RW          524    .bss.activetd       conductor_default.o
    0x200010b4        -       0x00000010   Zero   RW          142    .bss.block_base     memory.o
    0x200010c4        -       0x00000013   Zero   RW          443    .bss.csicap         terminal.o
    0x200010d7   COMPRESSED   0x00000001   PAD
    0x200010d8        -       0x00000018   Zero   RW         1057    .bss.dev_uart2      dev_usart.o
    0x200010f0        -       0x00000004   Zero   RW           73    .bss.devbase        device.o
    0x200010f4        -       0x00000010   Zero   RW          143    .bss.flat_base      memory.o
    0x20001104        -       0x00000041   Zero   RW          442    .bss.get_string_after_cursor.strbuf  terminal.o
    0x20001145        -       0x00002000   Zero   RW          464    .bss.idle_stack     boot.o
```

可以看到 Load Addr 中标记的是 `COMPRESSED`，并没有对应的 Load Region 地址，但是我们可以从编译器导出的符号可以看到对应的 RW 节的 Load Address：

```elixir
# RW 的 load address
    Load$$RW_IRAM1$$RW$$Base                 0x08004588   Number         0  anon$$obj.o ABSOLUTE
    Load$$RW_IRAM1$$RW$$Limit                0x080045f0   Number         0  anon$$obj.o ABSOLUTE
# RW 的 execution address
    Image$$RW_IRAM1$$RW$$Base                0x20000000   Number         0  anon$$obj.o ABSOLUTE
    Image$$RW_IRAM1$$ZI$$Limit               0x20008080   Number         0  anon$$obj.o ABSOLUTE
## 至于为什么两者的空间不同，我也不知道，反正 0x20000068 到 ZI 起始处之间的 RAM 程序中没有使用到，就是因为这个原因，我在 copy 数据时使用的 Load$$RW_IRAM1$$RW$$Limit - Load$$RW_IRAM1$$RW$$Base
```

可以看出我们需要将 0x08004588~0x080045f0 之间的数据复制到 0x20000000~0x20000068 中，而 0x08004588~0x080045f0 中的数据可以从 elf 中获得，可以使用 keil 进行 debug 然后在 memory 窗口输入 0x08004588 地址得到，这里我使用 readelf 获得：

```shell
# 查看 RW 的节名称，在链接脚本中是 RW_IRAM1，我们确认一下
> readelf -S matrix.axf
Section Headers:
  [Nr] Name              Type            Addr     Off    Size   ES Flg Lk Inf Al
  [ 0]                   NULL            00000000 000000 000000 00      0   0  0
  [ 1] ER_IROM1          PROGBITS        08000000 000038 004578 00  AX  0   0  4
  [ 2] mxboardinit       PROGBITS        08004578 0045b0 000010 00  WA  0   0  4
  [ 3] RW_IRAM1          PROGBITS        20000000 0045c0 000068 00  WA  0   0  8   ``` RW
  [ 4] RW_IRAM1          NOBITS          20001050 004628 007030 00  WA  0   0  4   ``` ZI
# 查看 RW 中的数据
> readelf -x 3 matrix.axf    ``` 3 是节下标
Hex dump of section 'RW_IRAM1':
  0x20000000 6132012f 55310008 c5110008 5d110008 a2./U1......]...    ``` 前 8 个字节是 console_info 初始化数据
  0x20000010 49372c08 2d370008 19380008 29382c08 I7,.-7...8..)8,.
  0x20000020 39370008 69400008 43405608 45400008 97..i@..C@V.E@..
  0x20000030 2f504000 086f4000 08504000 08564006 /P@..o@..P@..V@.
  0x20000040 ff084a40 000801ff 01ff01ff 01ff01ff ..J@............
  0x20000050 01ff01ff 01ff01ff 01ff01ff 01ff01ff ................
  0x20000060 01ff01ff 01250000                   .....%..
```

我们从 .map 文件中可以看到 0x20000000 处存放的是 console_info 结构体的初始化数据，解析如下：

```shell
console_info.dev = 0x2f013261
console_info.bufsize = 0x08003155
```

而在代码中 console_info 的初始化数据应该是 { 0, CONSOLE_BUF_SIZE }，CONSOLE_BUF_SIZE 现在的值为 256，这与 load region 中的值不符。

出现这个问题的原因是因为 arm compiler 6 默认会自动对 RW 节进行压缩，在 `armlink_user_guide` 文档中的 4.3.2 小节中有说明，这里我们简单处理，将自动压缩给关掉，只需要对 armlink 使用 ` --datacompressor off` 选项即可将其关掉，这样 RW 的 load region 中的数据就不会压缩了，我们可以直接将其原封不动地复制到 RAM 中。

## PUSH 和 POP 的 UNPREDICTABLE behaviour

如果使用 PUSH 和 POP 操作 PC 寄存器时，可能会遇到如下错误：

```shell
Error: A1477E: This register combination results in UNPREDICTABLE behaviour
```

这是由于我们使用了类似如下代码：

```shell
# 在 push 指令中不能对 PC 进行操作，因为 push 是多条指令，编译器不确定压栈的值是否是程序员想要的
push {r4, pc, lr, r12, r3, r2, r1, r0}
# pop 是可以将栈值弹出到 PC 中的，但是 PC 寄存器的位置必须是最右边，如 {lr, pc}，否则先 POP 了 PC，程序就跳转了
pop {pc, lr, r12, r3, r2, r1, r0} # pop 指令不能对 SP 进行操作
```

## AC6 代码不对警告（A1581W）

AC6 的汇编代码如果尺寸不对齐，编译器会自动补齐并发出警告：

```shell
Warning: A1581W: Added 2 bytes of padding at address
```

这种情况有 2 种方法解除该警告：

- 添加 nop 指令，使得代码尺寸对齐；
- 修改对齐方式（暂时还不知道怎么操作，可能是使用 ALIGN=1 这样的节属性）。

以下是错误示例：

```shell
__start         PROC
                EXPORT  __start [WEAK]
                IMPORT mxboot
                IMPORT clean_bss_section
                IMPORT copy_data_section
                ; clear the .bss section
                ldr r0, =clean_bss_section
                blx r0
                ; copy the .data's data from FLASH to RAM, need use `--datacompressor off` option in armlink that turn off auto COMPRESSED function
                ldr r0, =copy_data_section
                blx r0
                ; boot system
                ldr r0, =mxboot
                blx r0
                b .
                nop     ; fix the A1581W waring    ``` 这段代码如果不适用 nop 指令填充，就会报 A1581W 警告
                ENDP

                END
```

## AC6 汇编代码栈不对齐警告（L6306W）

当遇到一下错误：

```shell
Warning: L6306W: '~PRES8 (The user did not require code to preserve 8-byte data objects)' section xxx.o(.text) should not use the address of 'REQ8 (Code was permitted to depend on the 8-byte aligment of 8-byte data items)' function xxxxxxxxxx.
```

这说明我们写的汇编代码使用的栈不是 8 字节对齐的，一下是 ARM 社区相关的 ticket：

````shell
# https://developer.arm.com/documentation/ka003030/latest

All C code generated by the RealView compiler assumes that stack allocation is aligned on 8-byte boundaries. You must ensure that the assembler interrupt handler has an 8-byte aligned stack by specifying the PRESERVE8 directive at the beginning of your assembly file. For example:

```
    PRESERVE8
.
.
    AREA irq_asm, CODE, READONLY
```
````

因此我们只需要加上 `PRESERVE8` 即可。

## Keil 同名文件导致的 NOTE

当工程种在不同目录下有 2 个同名的文件（后缀名相同或不同），就会报此 NOTE，注意这不是警告：

```shell
Note: source file '..\..\..\..\..\driver\interrupt.c' - object file renamed from '.\Objects\interrupt.o' to '.\Objects\interrupt_1.o'.
```

由于我工程种在不同目录下包含 interrupt.c 和 interrupt.S 这两个文件，因此导致了 interrupt.c 编译出的 .o 文件被重命名了，这个 NOTE 不必在意。

有时候我们将工程种相同名称的文件该不同了之后，编译还是存在同样的问题，这是因为 Keil 有缓存，我们可以使用 `clean project` 并重启 Keil 软件的方法解决这个问题。

## AC6 全局变量可能不是 4 字节对齐

cortex-m4 架构要求 SP 指向的栈地址是 4 字节对齐的，但是 armcompiler 6 编译如下代码时，全局变量不是 4 字节对齐：

```c
static mx_thread_t idle_thread;
mx_uint8_t idle_stack[MX_DEFAULT_STACK_SIZE];    // idle_stack 的地址是 0x20008802
extern mx_int32_t idle (void);
static mx_int32_t idle_thread_entry (mx_void_pt param)
```

因此操作系统内核代码需要一个机制来让需要对齐的变量保持对齐，例如改为如下：

```c
static __attribute__((aligned (4))) mx_uint8_t idle_stack[MX_DEFAULT_STACK_SIZE];
```

这是 GCC 的扩展语法，兼容性不是很好，虽然 AC6 也支持。

## Cortex-M4 的 Thumb 状态引发错误

这本次移植实验中，最让人头疼的就是 Thumb 状态，手册上写的是 Cortex-M4 只支持 Thumb，但是它还提供了方法将 PSR.T 设置为 1。还有手册中说了无法通过 PSR 寄存器访问 T 位，只能通过 EPSR 读取，但实际上 PSR 是可以访问 T 位的。

将 PSR.T 设置为 1 的方法：

```tex
The Cortex-M4 processor only supports execution of instructions in Thumb state. The 
following can clear the T bit to 0:
- Instructions BLX, BX and POP{PC}
- Restoration from the stacked xPSR value on an exception return
- Bit[0] of the vector value on an exception entry or reset
```

至此我们要知道一点，PSR.T 千万不能为 1。以下是移植过程中由于该问题引发的 3 个错误。

- mx_thread_switch 切换 `由 mx_thread_switch_interrupt 保存上下文` 的线程时：

```shell
Cortex-m4 在进入中断后，会将 PC+4 的值（即下一条指令地址）压入栈中，但是这个地址的 bit[0] 是为 0 的，而在 CPU 的状态为 Thread 模式下，写入到 PC 中的值 bit[0] 必须为 1，否则会触发 HardFault。
因此我的做法是将增加一条汇编指令将 bit[0] 设为 0。
```

- mx_thread_switch_interrupt 切换 `由 mx_thread_switch 保存上下文` 的线程时：

```shell
Cortex-m4 我们在进行函数调用时，编译器会将返回地址保存到 lr 寄存器中，这个地址的 bit[0] = 1，但是上文说过中断时保存的 PC 值的 bit[0] = 0，因此为了保持一致，我增加了一条指令将 lr 中的 bit[0] 设置为 0 后防止到 SP 对应的位置中。
疑问：我尝试不将 lr 中的 bit[0] 设置为 0，程序有时候也能正常运行，不知道为什么？
```

- 向 PSR 寄存器的 bit[24]，即 T 位写入 0 时：

```shell
Cortex-m4 系统中是不能通过指令操作 EPSR 寄存器的（EPSR 是 PSR 的一部分），这个寄存器是只读的，向 PSR[24] 写入 0 会引发错误，而在 PSR.T 可能会为 0，如果切换线程时（或中断返回时）我们就将 0 写入到 PSR.T，那么就会触发 HardFault。这个问题经常在 mx_thread_switch_interrupt 发生，因此我的做法是将 PSR.T 恒设置为 1。
```

> 以上 3 种情况都会触发 HardFault 错误：
>
> ​    - SCB->HFSR = 0x40000000
>
> ​    - SCB->CFSR = 0x20000

## Cortex-M4 的原子操作

在 Cortex-M4 架构中不支持 SWP 指令，取而代之的是 LDREX 和 STREX 指令，这两个指令是组合使用的，它能够实现在不同 CPU 模式之间的原子访问。

指令的基本原理如下：

1. LDREX 读取一个内存，同时内核会对该地址做一个标记；
2. 值读出来之后我们可能需要做一些判断或一些业务逻辑的事情，也可以不做任何处理；
3. 使用 STREX 将数据写入该内存地址，该指令会返回一个操作状态信息，返回 1 表示写入失败，返回 0 表示写入成功。

这里我们需要注意的是在相同的 CPU 模式下，使用 LDREX 标记内存后，STREX 是可以访问的，但是如果是在不同 CPU 模式，例如在 THREAD 模式下执行 LDREX 标记内存，那么在 HANDLER 模式下是无法使用 STREX 指令操作这块内存的。这样就保证了中断不会打断写入操作。

之前我一直有一个疑惑，那就是在相同模式下使用 LDREX - STREX 是无法做到原子操作的，例如在 THREAD 模式下，A 线程使用 LDREX 标记一个内存地址，在对取得的值进行判断处理的时被切换到 B 线程（只能是被中断切换），而 B 线程运行也是在 THREAD 模式下的，那么 B 线程使用 STREX 是可以访问 A 线程标记的地址的，这样 A B 两个线程就无法做到原子操作保护了。

针对这个问题，只能采取关全局中断保护，避免 A 线程在运行时被中断切换至 B 线程。那上面为什么说只能是被中断切换，有没有可能是 A 线程主动让出呢？答案是不可能，因为 LDREX - STREX 操作一般都是放在一个函数内完成的，非中断切换具有函数不可拆分特性，也就是必须等 LDREX - STREX 操作完成退出函数之后才能调用线程让出函数。

## bin 和 ihex

使用 objcopy 命令将 .elf 转化为机器 ”机器代码“ 时，通常有两种格式选择：binary/ihex，两者的具体区别在于 binary 是纯机器编码，而 ihex 是文本文件，目的是解决间 **间隙** 问题，具体内容见 《编译工具链综合学习笔记.docx》。

## Windows 的 Makefile 不区分大小写

Windows 和 Linux 文件系统的一大区别是文件系统是否区分大小写，Windows 系统是不缺分大小写的，因此在 Linux 下编译没问题的 Makefile 脚本在 Windows 下就会出问题：

```makefile
# 规则 1
$(OUTPUT)/%.o : %.s
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(AS) $(SFLAGS) $(I) -o $@ $<
	$(call CB_COMPILE, $@, $<)
# 规则 2
$(OUTPUT)/%.o : %.S
	$(CMSG)
	$(SILENT) mkdir -p $(@D)
	$(SILENT) $(AS) $(SFLAGS) $(I) -o $@ $<
	$(call CB_COMPILE, $@, $<)
```

当有一个 `.S` 的文件进行规则匹配时，会匹配到 `规则 1` 上，原因是 `规则 1` 写在 `规则 2` 的前面，因此最终生成的命令是：

```
armclang --target=arm-arm-none-eabi -mcpu=cortex-m4 atom.o atom.s
```

这里原本 `atom.S` 的文件名变成了 `atom.s` ，这就很有问题，因为这会导致 armclang 不识别汇编文件中的宏（只有 `.S` 文件中可以存在宏）。

我目前的解决方案是将 `规则 2` 写到 `规则 1` 的前面，后续再优化吧。
