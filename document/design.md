# Matrix OS 设计纪要

## 编译流程设计

Matrix 操作系统整个编译流程分为三大块：

1. menuconfig 配置，生成 .config 文件，最后生成 mxsetup.h；
2. meta 元编程，根据 mxsetup.h，将 config.mk.meta.S 转化成 config.mk；
3. 根 makefile 根据所有的 config.mk 编译系统，最终生成目标文件。

![编译流程示意图.drawio](mind-map/编译流程示意图.drawio.png)

从 Makefile 的角度上来说，是先调用 board/name/Makefile 然后通过 Kconfig 和 meta-coding 生成根 Makefile 所需要的 config.mk 文件，然后再调用根 Makefile 编译系统生成目标文件。此外 meta-coding 还会生成 lds 链接较能文件，它也是被根 Makefile 所需要的。

之所以要设计者两层结构，是因为我希望能在 config.mk.meta.S 中 实现根据配置编译不同的文件。

## 中断不能发生嵌套

原则：

```
A 中断不能嵌套自身；
A 中断不能被 B 中断打断。
```

原因：

```
由于操作系统需要在中断中进行线程调度，如果发生嵌套并且在中断中进行调度，那么上下文环境就不知道怎么保存了，因此在本操作系统的设计过程中，禁止中断嵌套。
```

## 线程第一次启动的跳转点

线程第一次启动跳转的位置是 `thread_boot` 函数，在该函数内调用线程真正的入口函数，这样的设计是简化线程初始化，不用设置线程退出函数路径。

> 操作系统中所谓的可移植性，即尽可能使用 c 代码完成系统实现，对于需要使用汇编进行操作的部分则放到 CPU 架构端。

## 中断中线程调度的两种方式

1. 在中断中直接进行调度，访问调度算法，获取最高优先级的线程，然后进行调度

2. 在中断外进行调度，在中断中设置并跳转到一个固定的函数，并在该函数中进行线程调度

第2种方式并不能提高中断的响应速度，因为即使在中断外切换中断，也需要关闭全局中断，保证线程调度算法的原子性操作。womegn

目前采用的是第一种方式实现，简单。

## 线程结构体中的 timer 作用

线程 timer 的作用是用于对运行状态或非运行状态的倒计时，这两个状态互相冲突，因此只需要有一个 timer 对象即可实现。

## Shell 控制台设计

Shell 程序具体实现细节如下：

- 可以指定输入词库，即查找字符集，可以指定多个；

- 命令的参数提示，除了类似与 Linux 那样的命令提示以外，还需要命令阴影提示；

- ~~命令执行结果（实现不了，大部分 shell 控制台不兼容）~~；

## 内存管理

### mmflat

平坦内存分配算法，以下是平坦内存分配算法模型框图：

![mmflat_overview.drawio](figures/design/mmflat_overview.drawio.png)

该内存管理模型分为 2 个部分，分别是 descriptor 和 element，其中 element 有由 head 和 payload 组成。所有的 element 按照相邻关系形成一个双向链表（list），该链表被 descriptor.base 指向，所有未被使用（noused）的 element 形成一个双向链表（flist），该链表被 descriptor.fbase 指向。

> 注意：链表 list 中的 element 在内存关系上必须是相邻关系。

如果一个 element 是被使用，则其 flist.prev 和 flist.next 为 null。

分配内存时，从 descriptor.fbase 链表上找合适的 element，如果 descriptor.fbase == null 则表示 memory region 中没有可用的空闲内存了，或者判断 descriptor.fsize == 0 是一样的道理。分配内存时需要检查 element.payload 的大小减去需要分配的大小，剩余的空间是否能够再创建一个 element，即 `payload_size - free_size >= (SIZEOF_HEAD + MX_CPU_BITWIDE_BYTE)`，否则将这个 element 都分配出去。

释放内存时，需要遍历 descriptor.base 链表，检查需要释放的地址是否位于其 payload 的地址空间内，如果在则需要标记该 element 为 noused，同时还需要检查该 element 的相邻 element 是否为 noused，如果是则需要合并。

## 设备驱动

设备驱动整体框图如下：

![driver_overview.drawio](./figures/design/driver_overview.drawio.png)

其中串行异步设备是一类带有中断的设备，而串行同步设备则是一类不带中断的设备。

## 文件系统

文件系统整体框图如下：

![fs_overview.drawio](figures/design/fs_overview.drawio.png)

# 重大变故

## 支持 SWP 原子操作

为了让编译器支持原子操作指令 SWP 进行如下变更。

修改 board/qemu/virt/Makefile 文件中的编译选项：

```
export CFLAGS		:= -c -nostdlib -Wl,-gc-sections -march=armv8-a+nofp+nosimd
改为
export CFLAGS		:= -c -nostdlib -Wl,-gc-sections -march=armv8.1-a+nofp+nosimd
```

qemu 的 -cpu 选项更改为 "max"：

```
qemu-system-aarch64 -cpu max -M virt,gic-version=3 -kernel ./build/matrix.bin -nographic
```

## 开启 MMU

为了给操作系统添加 MMU 功能，我们需要将链接脚本中的地址改为虚拟地址，详细内容见 question.md 中记录的内容。

MMU 功能提交记录分界线：23fb62e3f821a100638fd78982531084f65dd94e。

### 内核地址空间划分

为了更好地适配 MMU，重新布局了内核地址空间：

![memory_mangement.drawio](./mind-map/memory_mangement.drawio.png)

从上图可以看出，heap 的地址空间被放到了 stack 后面。

SVMA memory space 的用途是存放 level0 页表，和一些内存管理相关的信息。

### 关于 SVMA

System Virtual Memory Architecture (SVMA)，系统虚拟内存架构，它是 Matrix 操作系统为了兼容不同的硬件 MMU 而设计出来的系统架构。

SVMA memory space 是一段物理地址空间，它是给 SVMA 使用的一段内存，用于记录信息等。