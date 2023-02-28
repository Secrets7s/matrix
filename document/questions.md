# 记录开发中遇到的问题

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