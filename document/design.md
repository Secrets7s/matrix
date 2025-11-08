# Matrix OS 设计纪要

## 编译流程设计

Matrix 操作系统整个编译流程分为三大块：

1. menuconfig 配置，生成 .config 文件，最后生成 mxsetup.h；
2. meta 元编程，根据 mxsetup.h，将 config.mk.meta.S 转化成 config.mk；
3. 根 makefile 根据所有的 config.mk 编译系统，最终生成目标文件。

![编译流程示意图.drawio](mind-map/编译流程示意图.drawio.png)

从 Makefile 的角度上来说，是先调用 board/name/Makefile 然后通过 Kconfig 和 meta-coding 生成根 Makefile 所需要的 config.mk 文件，然后再调用根 Makefile 编译系统生成目标文件。此外 meta-coding 还会生成 lds 链接脚本文件。

编译框架所有使用到的路径均为 *绝对路径* ，因此传递路径时均需要使用绝对路径。这样设计的目的是为了让部分代码（如板级代码）可以脱离内核文件夹进行编译，即板级代码不一定非要放到 $(matrix)/board 文件夹下。

### 根 Makefile

该文件存在的目的是为了整合和调度内核中所有的 Makefile 脚本，外部在访问内核的 Makefile 脚本时唯一的访问路径就是它，且调用时需要使用 `make -C` 而不是 `make -f` ，以防止路径混乱。

### common.mk

该文件存放一些通用的数据。

### compile.mk

该文件专门用于编译内核，由根 Makefile 调用，因此通常用户是不需要关心其中的内容的，它需要的参数如下：

```shell
# 必选参数
$(CC)：编译器
$(AS)：汇编器
$(LD)：静态链接器
$(BOARDPATH)：板级路径（绝对路径）
$(CFLAGS)：编译器参数
$(SFLAGS)：汇编器参数
$(LFLAGS)：静态链接器参数
$(SRCDIRS)：源文件 .c 文件夹（绝对路径）
$(INCDIRS)：源文件 .h 文件夹（绝对路径）
$(IGNORES)：需要忽略的源文件 .c 路径（绝对路径）
# 可选参数
$(TARGET)：生成的目标文件名称，默认为 matrix
$(V)：是否显示详细信息，V=1 为显示（必须由命令行传入）
```

板级文件夹的位置有以下三种情况：

1. 板级文件夹包含内核文件夹；
2. 板级文件夹位于内核文件夹外部，且没有包含关系；
3. 板级文件夹位于内核文件夹内部。

无论是以上哪种情况，其生成文件（build）文件夹的结构必须如下：

```shell
build/
├── arch
├── board		# 板级产物的存放位置
│   ├── drv
│   └── src
│       ├── idle.o
│       └── main.o
├── driver
├── itc
├── kprocess
├── matrix.bin
├── matrix.dump
├── matrix.elf
├── matrix.map
├── matrix.sym
├── memory
├── portable
├── shell
├── system
├── task
└── utils
```

可以看到内核文件产物存放在 build 文件夹下，而板级文件产物存放在 build/board 下，上述 *情况 2* 的处理方式最为简单，因为板级文件夹和内核文件夹的路径互不干扰，而 *情况 1* 和 *情况 2* 就需要特殊处理了，因为他们互为包含关系，举例说明：

```shell
# 情况 1
内核路径：/home/elvis/virt/matrix
板级路径：/home/elvis/virt
# 情况 3
内核路径：/home/elvis/matrix
板级路径：/home/elvis/matrix/virt
```

而在处理板级路径和内核路径时是有先后顺序的，以下是 Makefile 中的部分代码：

```makefile
# 先处理板级路径
OBJS	:= $(patsubst $(BOARDPATH)/%.c,$(BOARDPATH)/build/board/%.o,$(SRCFILES))
# 再处理内核路径
OBJS	:= $(patsubst $(ROOTPATH)/%.c,$(BOARDPATH)/build/%.o,$(OBJS))
```

这样一来 *情况 3* 处理起来没有任何问题，因为板级路径比内核路径长，必须先处理它才能得到想要的效果，但是如果以上的规则用来处理 *情况 1* ，由于 *情况 1* 的板级路径较短，因此 *行 2* 的规则也适用处理内核路径，这样 *行 4* 就不会被执行，处理的结果也发生了变化。

为了解决上述问题，在 Makefile 中需要判断当前文件夹结构属于 *情况 1* 还是 *情况 2* ，代码如下：

```makefile
# check whether the board folder contain matrix
ISCONTAIN_MX := $(and $(filter $(BOARDPATH)/%,$(ROOTPATH)),$(if $(filter $(BOARDPATH),$(ROOTPATH)),,yes))

ifeq ($(ISCONTAIN_MX),yes)
# generate kernel objects (must be first)
OBJS		:= $(patsubst $(ROOTPATH)/%.c,$(BOARDPATH)/build/%.o,$(SRCFILES))
# generate board objects
OBJS		:= $(patsubst $(BOARDPATH)/%.c,$(BOARDPATH)/build/board/%.o,$(OBJS))
else
# generate board objects (must be first)
OBJS		:= $(patsubst $(BOARDPATH)/%.c,$(BOARDPATH)/build/board/%.o,$(SRCFILES))
# generate kernel objects
OBJS		:= $(patsubst $(ROOTPATH)/%.c,$(BOARDPATH)/build/%.o,$(OBJS))
endif
```

变量 **ISCONTAIN_MX** 适用于判断是否为 *情况 1* ，然后针对不同情况调整处理路径的顺序。

此外还有一种比较另类的情况，那就是部分文件放到了板级文件的上层文件夹中，例如 `f4/fwlib/core` 这样的情况，板级文件夹 `core` 在像内核传递编译文件路径时采用了 `$(BOARDPATH)/../fwlib/xxx` 这样的形式，这种情况是可以被正确处理的：

```shell
# 处理前
D:/temporary/f4/core/../fwlib/CMSIS/STM32F4xx/Source/system_stm32f4xx.c
# 处理后
D:/temporary/f4/core/build/board/../fwlib/CMSIS/STM32F4xx/Source/system_stm32f4xx.o
```

可以看到最终 `system_stm32f4xx.o` 会被放到 `build/board` 的上一层目录，也就是 `build` 目录，这样它就和内核文件产物同根了，不过也无伤大雅。但是千万不用引用上上层文件，例如 `$(BOARDPATH)/../../fwlib/xxx` 这样生成的产物就会放到 `build/board` 的上上层，也就是根板级文件同根，这样会很奇怪。

在日志打印时为了让日志短一点，会将以内核路径为基础，进行相对路径处理，而位于内核文件夹外的路径则不处理。

## 代码提交流程

为了让系统进化历程更加清晰，因此规定以下代码提交流程，当需要新增或修改功能时：

1. 确认新增或修改的功能属于哪个模块；
2. 确认该模块是否有对应的远程分支，如果有则继续在该分支上开发，如果没有则创建新分支；
3. 在分支上进行开发，此时提交记录可以随意一点；
4. 完成开发后切换到 master 分支并 merge 开发分支；
5. 在 master 分支使用 `rebase -i` 合并所有提交记录为一条，并规范提交说明；
6. 提交本地 master 分支。

这样做的好处是在 master 分支上的提交记录非常简洁明了，而如果想知道具体的开发进程，可以切换到开发分支上查看。

> 注意：开发前需要做好功能划分，单次 master 提交不可跨越多个功能特性，并且提交时只能有一条提交记录。

## 函数命名规则

注册类函数命名规则：

- 静态注册：xxx_mount(); - xxx_umount();
- 动态注册：xxx_create(); - xxx_delete();
- 静态注册宏（static 对象）：xxx_register(); - xxx_umount(); // 取消注册与静态注册相同。

钩子函数：

- xxx_hook(); - xxx_uhook();

需要嵌套调用：

- 在函数后面添加 _nest 后缀；

初始化数据：

- xxx_init();

局部使能控制：

- xxx_suspend(); - xxx_resume();

## 工具类

### elf 解析器

帮助解析 elf 文件，该工具参照官方文档（elf-64-gen.pdf）编写，它有 32 位和 64 位之分，用于解析不同位数的 elf 格式的文件。

elf 解析器包含了基本的数据结构定义，以及常用的解析宏（函数）定义，它的基本内容如下：

- 基本数据结构定义：
  - mx_elfxx_ehdr_t：用于解析 elf 头，此外还定义了相关的属性数值；
  - mx_elfxx_shdr_t：用于解析节头表中的项，此外还定义了相关的属性数值；
  - mx_elfxx_sym_t：用于解析符号表中的项，此外还定义了相关的属性数值；
  - mx_elfxx_rel(a)_t：用于解析重定位表中的项，此外还定义了相关的属性数值；
  - mx_elfxx_dyn_t：用于解析动态表中的项，此外还定义了相关的属性数值；
  - mx_elfxx_phdr_t：用于解析程序头中的项，此外还定义了相关的属性数值；
- 原生的解析工具：用于简单地解析 elf 文件中的内容，只提供了一些简单的工具，复杂的解析还需借助 *结构化解析工具* ，否则会造成重复解析影响性能
  - mx_elfxx_obj_ehdr：获取文件的 mx_elfxx_ehdr_t 对象；
  - mx_elfxx_obj_phdr：获取文件的 mx_elf64_phdr_t 对象；
  - mx_elfxx_obj_shdr：获取文件的节头表，返回一个 mx_elf64_shdr_t 数组；
  - mx_elfxx_obj_shdr_shstrtab：获取存放节名称的字符串节的节头（.shstrtab）；
  - mx_elfxx_obj_section_paddr：获取指定节头对应的节的物理地址，即 *文件中的偏移 + 文件地址* ；
  - mx_elfxx_obj_shdr_name：获取指定节的名称；
  - mx_elfxx_obj_phdr_foreach：循环遍历文件中的程序头表的项；
  - mx_elfxx_obj_shdr_foreach：循环遍历文件中的节头表的项；
- 结构化解析工具：这是 elf 解析器的重点工具，它可以实现几乎所有的解析任务，它首先对 elf 文件进行粗粒度的解析并存放到 mx_elfxx_analysis_t 对象中，然后再基于此对象对文件进行进一步的解析，以此减少重复解析提升性能。

## 组件

### 基本概念

组件 **(component)** 用于不同功能功能模块之间的相互匹配，使得不同功能块之间可以有一个统一的配合方式，组合起来也更加方便。组件的核心思想是 **节点 + 调用流** ，每个组件可以看作一个节点，他们相互关联形成一个 **处理中枢** 。

![component_basic_arch.drawio](figures/design/component_basic_arch.drawio.png)

**星型结构** 和 **链式结构** 是组件的基本组成方式，此外他们可以叠加组合形成跟复杂的处理中枢。在整个组件系统中，数据也是一个组件，通常没有任何形式的内容会流向数据组件（也就是 linker）。

### 组件类型

组件的类型分为三种 `linkee` 、`linker` 、`linker&linkee` ，其中 linker 是主动链接者，它挂载成功后会主动链接 linkee 并触发 linkee 的 **事件（event）** ，linker&linkee 既能被 linker 链接，也可以主动链接其他 linkee 。

### 组件事件

每个组件有四种类型的 **事件（event）**，它们分别在组件处于不同状态时调用：

- `onmount`：在装载组件时调用；
- `onumount`：在卸载组件时调用；
- `onlinkup`：在检测到系统中有链接关系的 **双方都被装载时** 调用。调用 linkee 方的事件；
- `onlinkdown`：在检测到系统中有链接关系的 **任意一方被卸载时** 调用。调用 linkee 方的事件；

> onmount 和 onumount 这是可以设为 null 的，但是 onlinkup 和 onlinkdown 必须有！

函数原型如下：

```c
// 装载事件，一般完成该组件节点的初始化工作
void (*onmount) (mx_component_pt pself);
// 卸载事件，一般完成该组件节点的资源释放工作
void (*onumount) (mx_component_pt pself);
// 链接事件，完成配置流工作，通常是 linker 的配置信息交给 linkee，并完成初始化工作
mx_bool_t (*onlinkup) (mx_component_pt pself, mx_component_pt plinker);
// 断连事件，两个组件断开连接时，处理资源释放
void (*onlinkdown) (mx_component_pt pself, mx_component_pt plinker);
```

原本设计 `onlinkdown()` 事件是有 bool 类型的返回值的，但是在多节点场景中，用 `onlinkdown()` 决定卸载是否真的成功会有一些业务问题：

![linkee_component_onlinkdown_err.drawio](figures/design/linkee_component_onlinkdown_err.drawio.png)

因此为了避免这个问题，便取消了 `onlinkdown()` 的返回值，也就是说组件的卸载操作是绝对会成功的，不会由于占用等原因而卸载失败，占用问题可以在具体实现中完成。

### 匹配机制

在介绍匹配机制之前，我们首先看一下组件在系统中的几种状态：

- 未挂载：指组件还没有被挂载到系统中；
- 挂载并等待：指组件已经被挂载到系统中，但还未与其他组件链接
- 已链接：已经与其他组件完成链接；
- 已卸载：组件已完成卸载。

#### linker

linker 型的组件 *装载* 和 *卸载* 的流程如下：

![linker_component_mount.drawio](figures/design/linker_component_mount.drawio.png)

linker 的装载和卸载流程比较简单，是否成功完全取决于 `onlinkup()` 和 `onlinkdown()` 事件的成功与否。

#### linkee

linkee 型的组件 *装载* 和 *卸载* 的流程如下：

![linkee_component_mount.drawio](figures/design/linkee_component_mount.drawio.png)

linkee 型的组件在 *装载* 时，会查找系统中的状态为 **挂载并等待** 的组件，并执行 `onlinkup()` 事件，当执行失败后会卸载系统中已知匹配的 linker 型组件，由于 linkee 组件安装是绝对会成功的，因此该匹配组件必须被卸载，否则会出现 *僵尸组件* ，默认情况下只删除一级（策略1）：

![linkee_component_mount_err.drawio](figures/design/linkee_component_mount_err.drawio.png)

linkee 型的组件在 *卸载* 时，默认走 *策略1* ，即不会卸载与之对应的 linker 组件，但系统提供额外的手段，支持在卸载 linkee 时卸载其对应的所有的子组件，即 *策略2* 。

> 备注：linkee 在安装时是绝对会成功的！这一点不同于 linker。

#### linker&linkee

linker&linkee 型的组件在 *安装/卸载* 时其实就是将上面 linker 和 Linkee 的过程进行组装，唯一需要注意的是 linker&linkee 型的组件在安装时，先处理 linker 的部分，即先去匹配其对应的 linkee ，如果 `onlinkup()` 失败该组件安装失败，并且不会去处理其 linkee 的部分，也就是不会去匹配其他 linker 组件。

## 中断管理

### 禁止中断嵌套

由于操作系统需要在中断中进行线程调度，如果发生嵌套并且在中断中进行调度，那么上下文环境就不知道怎么保存了，因此在本操作系统的设计过程中，禁止中断嵌套。原则：

- A 中断不能嵌套自身；
- A 中断不能被 B 中断打断。

> Linux 中实际上是支持中断嵌套的，这块有待改进。

### 中断管理流程

对于中断向量表中的所有 **异步中断** 都需要调用 `vector_irq` 函数，该函数由 CPU 架构实现，主要功能是分发中断，其工作流程如下：

![interrupt_profile.drawio](figures/design/interrupt_profile.drawio.png)

- intrdflag：是一个全局变量，用于标记已进入中断，如果一个函数在中断或非中断环境下都可以调用，可以通过 `mx_interrupt_isentered` 函数获取当前是否处于中断中；
- intrdcontext：是一个全局变量，用于保存被中断线程的上下文保存的位置，如果在中断中调用 `中断线程切换函数` ，可能需要将 `vector_irq` 中保存上下文复制到其他地方。

### 中断钩子

为了可以更灵活地控制中断，在中断注册之后，第三方还可以将代码注册到中断处理函数中，中断处理函数地执行流变为如下：

![interrupt_injaction.drawio](figures/design/interrupt_injaction.drawio.png)

以中断号为 1 的处理函数为例，使用 `mx_interrupt_hook()` 函数可以将钩子函数挂到 *中断钩子列表* 上，在触发中断后，系统会依次调用这些函数。

> ~~目前只是简单地将中钩子入列表放到处理函数的后面运行，当下如果处理函数中调用了线程调度函数，则钩子函数是无法得到运行的，后面会修改调度函数避免这个问题。~~

### 数据结构

每个 CPU 都有自己的全局中断数组 `intrtable[MX_INTERRUPT_NUM]` ，每个数组项代表一个中断，其数据结构如下：

```c
typedef struct
{
    volatile mx_bool_t suspend;
    mx_string_pt name;
    mx_void_pt param;
    mx_dlist_pt hlist;
    mx_interrupt_handler_t handler;
} mx_interrupt_t, *mx_interrupt_pt;
```

- suspend：用于指示该中断是否被挂起，挂起后则硬件中断正常触发，只不过不调用处理函数；
- name：中断名称，目前仅用于调试使用，如果通过 `mx_interrupt_register` 进行注册时不指定 name ，则默认为 `"int+中断号"` ，例如 "int27" ；
- param：自定义参数，注册中断时传入，在中断触发后会传递给中断处理函数；
- hlist：指向 hook 函数链表；
- handler：中断处理函数地址。

一个中断可以挂多个钩子，它们形成一个链表，由 mx_interrupt_t.hlist 指向，钩子的数据结构如下：

```c
typedef struct
{
    mx_dlist_t dlist;
    mx_usize_t intno;
    mx_interrupt_handler_t handler;
} mx_interrupt_hook_t, *mx_interrupt_hook_pt;
```

- dlist：多个钩子串成一个链表；
- intno：钩子挂载的中断的中断号，之所以记录它是为了方便移除钩子，可以通过 mx_interrupt_hook_t 对象反推中断对象，而无需遍历；
- handler：钩子处理函数。

### 函数接口

本地 CPU 中断的开关函数，它们需要根据具体的架构实现：

```c
// 开关 CPU 本地中断
extern void mx_interrupt_disable (void);
extern void mx_interrupt_enable (void);
// 开关 CPU 本地中断，支持嵌套调用
extern mx_usize_t mx_interrupt_disable_nest (void);
extern void mx_interrupt_enable_nest (mx_usize_t state);
```

进入硬件中断后，为了能让系统知道，需要调用这个两个函数以修改全局状态，此外它们还负责完成中断线程调度工作（暂未实现）：

```c
// 进入硬件中断时调用，如 vector_irq
void mx_interrupt_enter (mx_void_pt context);
// 退出硬件中断前调用
void mx_interrupt_leave (void);
/* 这两个函数主要用于通知中断处理函数所调用的系统函数，当前是否处于中断状态 */
```

获取当前环境是否处于中断中：

```c
mx_bool_t mx_interrupt_isentered (void);
```

挂载和卸载中断处理函数：

```c
void mx_interrupt_mount (mx_interrupt_pt pinterrupt, mx_string_pt name,
                         mx_usize_t intno, mx_interrupt_handler_t handler, mx_void_pt param);
void mx_interrupt_umount (mx_usize_t intno);
```

安装和卸载钩子：

```c
void mx_interrupt_hook (mx_interrupt_hook_pt phook, mx_usize_t intno, mx_interrupt_handler_t handler);
void mx_interrupt_uhook (mx_interrupt_hook_pt phook);
```

挂起和恢复中断：

```c
void mx_interrupt_suspend (mx_usize_t intno);
void mx_interrupt_resume (mx_usize_t intno);
```

在硬件中断中（如 vector_irq）调用中断处理函数：

```c
void mx_interrupt_handle (mx_usize_t intno);
```

## 线程设计

### 线程状态

线程状态及切换示意图：

![thread_status.drawio](figures/design/thread_status.drawio.png)

### 线程第一次启动的跳转点

线程第一次启动跳转的位置是 `thread_boot` 函数，在该函数内调用线程真正的入口函数，这样的设计是简化线程初始化，不用设置线程退出函数路径。

> 操作系统中所谓的可移植性，即尽可能使用 c 代码完成系统实现，对于需要使用汇编进行操作的部分则放到 CPU 架构端。

### 线程调度流程

从系统层面上看，线程调度流程分为两个部分：

1. （**前置动作**）更改线程列表（Ready List）中的部分线程的状态；
2. 调用线程调度函数（非中断、中断）进行上下文切换。

需要注意的是这两个过程是 *连续的* 不能被打断的，否则就会出现问题。前置动作必须存在，除非是同优先级的时间片轮转。

### 线程调度的两种情况

在操作系统中，线程切换的两种情况为：非中断下线程调度、中断下线程调度。

这两种调度方式需要互相 **兼容** ，也就是 `非中断线程调度` 所保存的上下文结构，能够被 `中断线程调度` 所加载，反之亦然。因此它两的 **上下文数据结构** 需要完全一致。

#### 非中断线程调度

此线程调度用于运行线程主动触发调度任务，当然在让出之前需要先修改线程列表的状态，否则调度的结果还是自身。

![thread_non_interrupt_switch_flow.drawio](figures/design/thread_non_interrupt_switch_flow.drawio.png)

#### 中断线程调度

此线程调度用于在中断中执行调度任务，同上面一样，在调用该函数之前首先需要修改线程列表的状态，修改完成之后调用该函数进行上下文切换。

![thread_interrupt_switch_flow.drawio](figures/design/thread_interrupt_switch_flow.drawio.png)

实际上用户在中断中不会直接调用该函数，而是调用 `mx_thread_schedule_interrupt_need` 函数设置一个标记量用于告诉系统 “我已经修改了线程列表的状态”，这样系统在退出中断前会执行实际的 *中断线程调度函数* 切换上下文。

中断线程调度函数由 `mx_interrupt_leave()` 函数进行调用，因为它是退出中断前必须要调用的函数。

#### 线程切换时工作细节

线程调度的完整过程如下：

1. 获取最高优先级线程，如果当前线程也处于该优先级，则获取当前优先级的下一个同优先级线程（时间片轮转）；
2. 判断最高优先级线程与当前线程是否为同一个，如果相同则不进行任何操作，即直接返回；
3. 判断获取到的最高优先级线程是否存在与之优先级相同的线程，如果是则开启线程定时器进行计时；
4. 判断当前线程是否为 **RUNING** ，如果是则将状态切换为 **READY** ，并对其定时器进行操作；
5. 保存当前线程上下文，恢复最高优先级线程上下文，完成线程切换。

修改线程列表状态有两种情况（即调度之前的前置动作），一种是往线程列表中添加新的线程，这种情况下 *步骤 4* 的当前线程状态肯定为 `RUNING` ，将其修改为 `READY` 即可；另一种是修改当前线程的状态（修改为 `BLOCK` 或 `DEAD`），而 *步骤 4* 存在的意义就是这种情况，当前线程的状态不为 `RUNING` 说明 *步骤 4* 的工作内容被被提前至 *前置动作* 里面了，因此这里不需要处理当前线程的状态及定时器了。

> 备注：步骤 4 提至前置动作必须处理当前线程的定时器！

### 线程调度时的中断状态

非中断线程调度（中断可以嵌套）：

![thread_non_interrupt_switch.drawio](figures/design/thread_non_interrupt_switch.drawio.png)

中断线程调度：

![thread_interrupt_switch.drawio](figures/design/thread_interrupt_switch.drawio.png)

无论是 `中断线程调度` 还是 `非中断线程调度` ，在 **切换前** 都会将当前线程的中断情况保存到当前线程的上下文中，而在 **切换时** CPU 都必须有能力在 **调度的瞬间** 完成中断状态的切换，以 ARMv8 架构为例，当执行 ERET 命令进行上下文切换前，是不会操作中断状态的，只有执行了 ERET 命令后，SPSR_EL1 中保存的中断状态才会弹出 PSTATE 中从而影响中断（打开或关闭），因此在执行 ERET 命令前我们设置好 SPSR_EL1 即可完成上下文切换后的中断状态设置。

### 线程定时器

#### 时间片切换逻辑

每个线程在被调度函数运行前，都会检查当前是否有同优先级的线程，如果存在则启动定时器并切换到对应线程运行。同样当线程被调度函数打断时，会暂停当前的定时器（如果定时器正在运行）。

在系统中存在一个硬件定时器（如 systick/gtimer）对软件定时器的 `mx_timer_tick()` 进行周期性调用，在这个函数中会对所有线程中的定时器（不仅限于）进行 `-1` 操作，当有定时器超时则会调用 **超时回调函数** ，而线程的超时回调函数是固定的 `thread_timer_handler()` ，该函数会修改线程的状态，并调用 `mx_thread_schedule_interrupt_need()` 函数通知系统在退出中断前进行线程调度工作。

![thread_timer_switch.drawio](figures/design/thread_timer_switch.drawio.png)

时间片轮转的定时器中断中，只需要 *复位并暂停定时器* 即可，调度器会自动调度同优先级的下一个线程并运行。

#### 阻塞线程唤醒逻辑

线程在阻塞时（设置为 `BLOCK`）可能会设置定时器进行超时唤醒，此时的流程与 *时间片切换逻辑* 类似，只不过在 `thread_timer_handler()` 函数中需要做以下事情：

1. 将定时器对应的线程加入到系统 *线程队列* ，并设置为 READY 状态；
2. 将定时器的定时值设置为时间片轮转的默认值（通常为 20ms），因为之前将其设置为阻塞时长；
3. 设置 `interrupt_schedule_needed=true` 通信内核退出中断前进行线程调度。

其余的操作跟上图一样。

### 非中断调度的特殊情况

正常情况下 **非中断线程调度函数** 是不需要触发中断的，但是部分 CPU 架构（如 CortexM4）的线程切换需要用到中断，而 **非中断调度函数** 内部的主要工作不再是上述内容，而只是触发调度所需的中断（如 PENDSV），因此在系统中将 **非中断线程调度函数** 定义为 **弱函数** ，这样如果部分架构需要自己实现 **非中断线程调度函数** 则可直接实现并覆盖系统中现有的 **非中断线程调度函数** 。

```mermaid
flowchart LR
	subgraph mx_thread_schedule
	触发中断
	end
	mx_thread_schedule --> 中断处理函数
	subgraph 中断处理函数
	mx_thread_schedule_interrupt
	end
```

其实套用这种思想，只要在一个 CPU 架构中能通过软件指令触发某个中断，我们就可以利用它进行上下文切换，这样我们就不需要现有的那种 **非中断上下调度函数** 了，实现起来也简单很多，不需要实现 `mx_thread_switch()` 函数了。

### break count (bcount)

`bcount` 的作用是记录线程被唤醒（非超时）时，定时器的 `curcnt` 值，即被中断时定时器已经运行的时间。例如在使用 `mx_thread_resume` 函数时如果目标线程的定时器处于 `运行态` ，则会将定时器当前的 `curcnt` 值记录到 `bcount` 变量中。

需要注意的是并没有指定的场景会将 `bcount` 值复位，在访问该变量时需要有 **连续性** ，即线程被唤醒后立即访问，且需要在中断打开之前访问，否则该值可能被覆盖。

在访问 `bcount` 值时最好对其进行复位操作，调用 `mx_thread_bcountc()` 函数可以完成读取并复位操作。

> 添加此功能的目的是为了解决信号量中无法得知阻塞线程是被 sign 函数唤醒的还是由于线程的定时器超时而被唤醒的。

## 线程同步

### 原子操作

在单核 CPU 下绝大多数的同步问题都可以通过关中断来避免，但是在多核 CPU 下仅仅通过关中断是无法满足同步要求的，因为它们是并发运行，这种情况通常在 CPU 架构层面会提供一些手段（如原子指令）来满足要求。

原子操作的核心是 `读 - 改 - 写` 为一个整体操作，只要这个操作一开始就无法停止直至完成，其中间状态是不会被其他人（中断、其他核心）观察到：

![atom_concept.drawio](figures/design/atom_concept.drawio.png)

由上图可以看出，当进行原子操作时，本地的所有操作都需要等待原子操作结束后开始，包括中断。而其他核心上除了尝试打断正在进行的原子操作的动作会被阻塞，其他的操作都可以并行进行。

#### 交换操作

交换操指的是 *原子地* 将两个变量的值进行交换，这是最基础也是最重要的原子操作，针对单核和多核的实现方式如下：

- 单核：直接关 CPU 中断即可，这样在操作过程中只要不手动切换线程则满足原子性。当然单核也可以使用 LL/SC 方案；
- 多核：必须使用架构提供的原子指令实现，例如 SWP 指令。

目前高性能的 CPU 已经摒弃了 SWP 这种会锁数据总线的原子操作指令，该指令执行的期间总线都是被锁住的，这导致其他核心竞争资源时的性能瓶颈（其他核心访问 SWP 操作的地址会被阻塞住，直至 SWP 完成），这听上去不就是等 SWP 一条指令嘛，但实际上总线响应是有延迟的，~~另外 SWP 是需要访问内存的（不一定）~~，速度并不快。因此现在普遍采用 LL/SC 方案：

```c
// 示意代码：原子交换（*ptr = new_val，返回旧值）
atomic_swap:
    mov     x2, x0          // x0 = ptr, x1 = new_val
retry:
    ldxr    x0, [x2]        // 独占加载旧值（标记内存）
    stxr    w3, x1, [x2]    // 尝试存储新值
    cbnz    w3, retry       // 若失败（w3!=0），重试
    ret
```

> Cortex-M 系列也支持 LL/SC 方案，它们使用的指令是 strex 和 ldrex ，它们与上面的 stxr 和 ldxr 一样，都是读时标记总线地址，写时判断总线地址是否被标记，如果被标记则可以写入，否则不能写入。一个被标记的地址只有被 stxr 写入后或其他核心修改过后才会清除标记，因此我们要实现交换操作，则需要不断尝试直至成功。
>
> LL/SC 方案是一个很好的优化思路，它的核心思想是把 *所有人都等待你改成你等待所有人* ，这样影响范围就变得非常小。

~~在定义 `mx_usize_t mx_atom_swp (mx_usize_t newv, mx_usize_pt var);` 函数时考虑过是否将 var 变量定义成 volatile 类型，但仔细想想没必要，因为交换操作通常在局部（函数内）使用，可以利用缓存特性（别总是把 cache 和 volatile 语义弄混）。~~

在定义 `mx_usize_t mx_atom_swp (mx_usize_t newv, volatile mx_usize_pt var);` 函数时考虑过是否将 var 变量定义成 volatile 类型。在实现上，mx_atom_swp 函数通常是使用汇编指令实现且必定会对 var 变量的内存地址进行读写，因此编译器不会去优化。但在语义上需要通过 volatile 告知编译器或程序员，这样在它们在掉用该函数时可以注意到额外信息。

> 注意：交换操作指的是交换单个变量的值，而不是交换两个变量的值，取名 swp 实则有点混淆，shift-in shift-out 则更为形象，shift-out 指定变量的同时 shift-in 一个新值进去，有点类似于 SPI 通信的移位操作。
>
> 之所以将 newv 放置在第一个参数位置是为了汇编代码实现时少一行代码，即复制返回值寄存器。

#### 原子标记

这个是原子操作的核心，一般需要按照不同的架构来实现（如果是单核则不需要），它实现的功能是设置一个标记量来保护资源，如果标记量为 *置位* 状态则表示资源正在被使用，如果标记量为 *复位* 状态则表示资源未被使用。所有线程或中断在访问资源时需要先观察标记量。

##### 上锁

原子标记 *上锁* 实现原理如下：

![atom_flag.drawio](figures/design/atom_flag.drawio.png)

> 如果 Flag 被占用，则其存储的值为 0x5A ，尝试占用者写 0x5A 不会破坏已占用者写入的内容，尝试占用者占用失败后也无需其他操作。

在单核系统中，上图的步骤 1、2、3 可以使用中断保证原子性，在多核系统中则需要架构的原子指令支持，例如 SWP 指令完成这个交换过程。

原子标记上锁成功后可以设置一个持有者信息 owner ，可以是一个任意较为唯一的数（通常使用全局变量地址），解锁时可以根据该信息判断是否持有者在进行解锁，防止意外操作。

##### 解锁（已弃用）

原子标记 *解锁* 过程相对简单，直接判断解锁者是否为该锁的持有者，如果是则设置 Flag 为未使用状态，反之则不做任何处理。这个过程不用担心任何同步操作，因为假设你是持有者，别人不会动你的锁，假设你不是持有者，你也不会动别人的锁。

在此之前一种很美好，起初我想的是 owner 只有两个状态（null 和非 null），这就有问题了，当一个没有锁的 flag 在被解锁时，则会遇到以下极端 **异常** 情况：

![atom_flag_error.drawio ](figures/design/atom_flag_error.drawio.png)

解决以上问题有两种方案：

1. 解锁前先上锁；
2. owner 不能只有两种状态而是需要第三种上锁态，那既然这样为什么不把 flag 和 owner 合二为一尼？？当然不能！！因为锁操作大家必须都约定好写入相同的值（0x5A）。有想法的同学会说能不能先判断 owner 得到是否已上锁的信息然后再判断 owner ，答案是会遇到同上面相同的问题。

方案 1 需根据不同架构来实现，这样增加移植负担；方案 2 则可以写成通用的函数，只不过需要规定一个第三种状态，<u>null</u> 表示未上锁，<u>1</u> 表示已上锁但无持有者信息，<u>其他值</u> 表示上锁且有持有者信息，解锁时的判断如下：

- null：解锁时看到为 null 则不做任何操作；
- 1：直接解锁；
- 其他值：不能解锁。

> 为什么用 1 而不用 -1 尼，因为 0 一般表示空指针，而 0 附近的值也可以作为空指针，Windows 就是这样搞的，前 64k 都作为空指针域。

> 此方案已证实不行，假设 A B 两个核心同时解锁一个没有持有者信息且已经锁定的 Flag，A B 同时判断 owner==1 为 true ，此时 A B 都准备解锁，即设置 owner=0 & flag=unlock，假设 A 成功操作了，而 B 在操作成功前被阻塞，跟糟糕的是此时来了一个 C 进行上锁操作并且成功，当 B 阻塞通过后继续完成剩下的操作，则此时 Flag 又变成未锁定的状态，这就出现了问题。
>
> <u>因此可以看出，只要出现先后顺序的操作，在没有原子量进行约束的情况下，很难保证原子性，特别是在多核极端情况下</u>。

![atom_flag_error2.drawio](figures/design/atom_flag_error2.drawio.png)

##### 解锁

原子标记 *解锁* 的步骤同 *上锁* 的步骤类似，先对 Flag 进行上锁，然后再判断自己是否为锁的拥有者，如果是则解锁，否则不做任何操作。

由前面 *已弃用* 案例的错误分析图（上图）可以看出，上锁时必须设置 owner ，不能容许多方同时解锁，否则多方同时解锁会出现竞争问题。

此时有同学会想，在允许不设置 owner 的情况下，我保证成对使用 lock 和 unlock 不就好了，这样确实可以，也就是说只有获取锁的人才能够有解锁动作。

##### 数据结构

原子标记的数据结构定义如下：

```c
typedef struct
{
    mx_usize_t lock;
    mx_void_pt owner;
} mx_atom_flag_t, *mx_atom_flag_pt;
```

- lock：作为标记量的内存，如果值为 MX_ATOM_FLAG_LOCKED 则表示 flag 锁定，反之表示未锁定。这个变量不需要定义为 volatile ，是因为它通常是将地址传入到 mx_atom_swp 中使用；
- owner：标记锁的持有者，null 也是一种合法的身份值，只不过请谨慎使用，相比于其他值，null 更容易被错误传入导致意外解锁。

##### 函数接口

初始化标记，这个函数用于防止新分配的 mx_atom_flag_t.lock == MX_ATOM_FLAG_LOCKED ，如果是静态分配的话，是否调用此函数则无所谓，因为会有 .bss 清 0 操作：

```c
void mx_atom_flag_init (mx_atom_flag_pt pflag);
```

标记上锁：

```c
mx_bool_t mx_atom_flag_lock (mx_atom_flag_pt pflag, mx_void_pt owner);
```

标记解锁：

```c
void mx_atom_flag_unlock (mx_atom_flag_pt pflag, mx_void_pt owner);
```

#### 原子运算

原子运算包含常见的数学运算，这些运算可以是不同 CPU 架构的具体实现（ARMv8 提供原子运算指令），也可以是系统默认的实现（基于原子操作）。使用 CPU 架构来实现性能优于系统的默认实现，但是增加了移植负担且不是所有的 CPU 架构都支持原子运算指令。

原子运算的数据结构：

```c
typedef struct
{
    volatile mx_usize_t operand;
    mx_spinlock_t spinlock;
} mx_atom_t, *mx_atom_pt;
```

- operand：运算对象，由于原子操作是同步的范畴，它通常用于同步作用，因此添加 volatile 修饰；
- spinlock：用于系统默认实现，如果使用架构提供的指令实现原子运算则该变量不使用。

为什么 operand 需要加 volatile ，看这张图：

![atomic_calc_error.drawio](figures/design/atomic_calc_error.drawio.png)

> 在 $O_0$ 优化等级下这段代码完全没问题，但是在 $O_3$ 等级下则 `"overflow"` 可能不会被打印，这是因为编译器可能会将 `atom_add()` 函数内联到线程 1 的执行函数中，这样一来在循环内就没必要每次写入变量 a 到内存了，直接使用寄存器会更快。
>
> 由于是原子运算是 atomic 操作，因此要名副其实才行，不能存在上述情况，因此需要加 volatile 修饰，就算内联了也强制编译器每次写入到内存（也有可能是 cache中，但由于 MESI 协议所以我们不用操心）中。
>
> ==高优化等级下，线程 2 中的 a 是从内存中读取 100 次还是 1 次？==

### 自旋锁

自旋锁是基于 *原子标记* 实现，当多方对同一个受保护资源进行访问操作时，先到者优先进行访问，其他人只能原地等待（轮询），直至退出访问。可以将自旋锁看做范围更大的原子指令，因为它与原子指令的特性完全相同，完全满足下图特点（引用原子操作中的图片）：

![atom_concept.drawio](figures/design/atom_concept.drawio.png)

从上图中可以总结出，实现自旋锁的要点是当进入临界区后，本地 CPU 中断一定要关掉，即将本地 CPU 中断推迟到临界区后，否则会产生死锁问题。其他 CPU 不用关闭中断，因为它们是异步的。

> 实际实现时，其他 CPU 在轮询锁状态时还是需要关中断的，因为只要获取到锁就不能允许响应本地中断，防止竞争条件出现，但是在轮询间隙可以打开中断，这样可以提高中断响应能力，此外不是所有中断都会竞争资源，不能一棍子打死。

自旋锁的数据结构：

```c
typedef struct
{
    mx_usize_t istate;
    volatile mx_usize_t flag;
} mx_spinlock_t, *mx_spinlock_pt;
```

- istate：获取到锁时的中断状态，用于支持嵌套调用；
- flag：自旋锁上锁的标记量，使用 volatile 是为了防止解锁时编译器优化导致不及时写入内存或 cache（上锁不用关心）。

> 曾经想将 istate 作为一个全局变量数组（每个 CPU 一个），因为想到它们使用时不会冲突，例如 CPUA 获取自旋锁后将 istates[CPUA.id] = istate，此时 istates[CPUA.id] 应该没人可以修改了，但是如果考虑到嵌套调用，则 istates[CPUA.id] 会被修改，例如此时 CPUA 尝试获取另一个锁，那么获取成功后，如果也修改 istates[CPUA.id]  则会出问题（中断用于都不会恢复了）。

自旋锁为什么不设计超时机制？因为自旋锁通常是粒度非常小的临界区所使用的，如果临界区过大则使用 mutex 了，因此不需要设计超时机制。

自旋锁解锁的条件相比原子标记苛刻一点，因为自旋锁没有持有者信息，因此解锁操作必须是持有者才能进行，否则会出现问题（实际上谁都可以解锁）。

![spinlock.drawio](figures/design/spinlock.drawio.png)

从上图可以观察到 2 个信息：

1. `mx_spinlock_t.istate` 并不会被 CPU B 争用，因为它关中断后立即又开中断了，istate 并不需要被保存；
2. CPU B 在获取失败后会立即打开中断一小段时间（几个指令周期），这让 CPU B 上的中断可以被执行。

> 注意：绝对不能嵌套上锁自身！！！否则 istate 会变成关闭中断的状态，这样中断就永远都退出不了了。另外需要注意的是，由于代码结构的问题，系统无法检测到是否嵌套自身。

### 读写自旋锁

我们知道 CPU 对内存访问的一个特性是 *可以并发读取，只能分时写入* ，因此读取和写入的临界条件是不同的，总结如下：

- 读取：排他不排己。即读时可以读，但读时不能写；
- 写入：排他又排己。即写时不可读，且写时不可写。

无论是读锁还是写锁，在获取成功后都需要像 *自旋锁* 那样关闭本地中断，读锁不能例外的原因是防止进入中断后进行写锁获取，这样就形成了死锁。

![spinlock_rw.drawio](figures/design/spinlock_rw.drawio.png)

由于读锁可以并发，因此每个 CPU 核心都需要一个地方用来存储 istate，这就是为什么每个读写自旋锁对象都有个 `istates[MX_CPU_NUM]` 数组。另外之所有不使用一个全局数组，也是跟自旋锁一样，也是为了避免嵌套锁操作（非自身嵌套）导致错误，详情见自旋锁示意图。

与自旋锁直接使用 flag 作为锁标记不同，读写自旋锁使用 rw 作为所标记，其中 rw = 0 时表示未上锁，rw = -1 表示读锁锁定，其他值表示读锁数量。flag 是用来保护 rw 读写操作的，访问 rw 前需要获取 flag 锁，访问结束后释放 flag 锁，以便于其他人可以访问 rw 。

> ~~注意：由于使用了 istates 数组，我们可以利用它来检查一个锁是否在一个核心上被嵌套调用了。（不可以，因为 istate 的值没有办法确定什么是无效值）~~

### 信号量的 volatile vc

给 `vc` 变量添加 `volatile` 关键字修饰的原因是因为在 `mx_semaphore_wait[forever]()` 函数中有这样一段代码：

```c
/* 示意代码 */
while (psem->vc == 0)
{
    /* do suspend and intert the thread to sem's suspend-chain,
       needn't enable interrupt before call the mx_thread_suspend function */
    mx_thread_suspend(activetd, mx_null, tick);	// 切换线程
}
```

这里我们明确知道 `psem->vc` 的值不会在本函数中被修改，而是被其他线程或中断修改，因此为了防止编译器继续使用存放在寄存器中的 vc 值，我们需要强制编译器重新从内存中读取 vc 的。

> 编译器在上下文中找不到有地方会修改 vc 值（While 中没有一个函数内会修改 vc ），因此会继续使用寄存器中的值而不是重新从内存中 load 。

因此类似的，只要编译器从上下文无法推断出变量是否被修改，则我们最保险的做法就是使用 volatile 进行修饰以强制编译器重新从内存中 Load ，这种无法推断的情况通常有两种，即上下文切换、中断。

## 控制台

Shell 程序具体实现细节如下：

- 可以指定输入词库，即查找字符集，可以指定多个；

- 命令的参数提示，除了类似与 Linux 那样的命令提示以外，还需要命令阴影提示；

- ~~命令执行结果（实现不了，大部分 shell 控制台不兼容）~~；

- 需要支持后台打印功能；

### 特性

- 符号 `;` 可用于将多个命令分开；
- 符号 `=` 可用于赋值操作；
- 符号 `$()` 用于内嵌命令；
- 符号 `${}` 或 `$var` 用于引用变量值；
- 符号 `''` 内部的内容不会被展开（==无整体性，待优化==）；
- 符号 `""` 内部的内容会被展开（==无整体性，待优化==）；
- 无结束符命令格式：`name xxx xxx xxx` ；
- 有结束符命令格式 1：`name xxx;xxx;xx; end` ，命令之间的 name 和 end 都不能相同；
- 有结束符命令格式 2：`name xxx;xxx; do xxx; done` ，do - done 是一个组合符号，多个命令可以通用；

### 命令格式

在 Matrix 控制台中支持 2 种类型的命令：

- 无结束符：没有特定结束符，命令默认以 `;` 或 `\0` 为结束符（echo xxx）；
- 有结束符：命令有指定的结束符，必须匹配到该结束符才行（if xxx fi）。

在使用命令注册函数时，通过 `.end` 属性来指定命令的结束符，如果不存在结束符则将其赋值为 null 。

具有结束符的命令，支持命令嵌套，即其中会包含其他的命令（非 $() 包含的命令）。

`do ... done` 是特殊的包含符号，类似于 `{}` 的作用，当命令的结束符为 `done` 则在嵌套技术时需要以 `do` 为左符号，而不是以 `.name` 为左符号（但嵌套计数还是以 `.name` 进行，因为只有 `do` 是不行的）。

对于有结束符的命令，结束符前必须使用 `;` 隔开，例如 `if xxx; fi` 。

### 命令的解析流程

![cmd_preview.drawio](figures/design/cmd_preview.drawio.png)

> 在代码中恢复 `\0 -> ;` 使用的是 arr 而非 arr_trimed 数组，原因是 arr_trimed 中会将空格变为 `\0` ，这样恢复时原本是空格的地方会被恢复成 `;` 。

对于控制台上输入的一条命令，其处理流程如下：

1. 对输入的字符串进行 `;` 切分，得到一个数组，其中每一项可能是 **无结束符命令** ，也可能是 **有结束符命令的一部分** ；
2. 从左往右遍历数组，判断该条数据是 **无结束符命令** 还是 **有结束符命令的一部分** ；
3. 如果是 **无结束符命令** 则先用语法解析器将命令进行展开（即处理 `$() ${}` 等），然后调用命令的回调函数；
4. 如果是 **有结束符命令** ，则找到结束符并获取整条命令，然后调用命令的回调函数，在回调函数内部使用语法解析器将命令展开，最后调用命令的回调函数。

在 **有结束符命令** 的回调含税中，按照自己的规则去处理 **内部命令** 并调用命令的回调函数，这其实是一个 **外递归** （A->B->A) 。

> 步骤 3 如果遇到 $() 则会触发命令执行的 **递归** 操作（当然也会有语法解析的递归操作），步骤 4 会触发命令执行的 **外递归** 操作。

步骤 3 和 4 最大的区别就在于 **语法解析** 工作是在 **执行回调函数** 的前还是后，之所以有这样的区别是因为我们需要保持 **原始命令** 传递到 **有结束符命令的回调函数** 中，假设回调函数内有一些循环访问变量的操作（如 `test $a = 0` ）就可以实时读取变量，否则的话 `$a` 会替换成为一个固定值，这样是没有意义的。

### 语法解析器

语法解析器用于解析语句中的 **语法单元** ，例如 `$(echo ${var})` ，采用递归进行层层解析，解析原理如下：

![syntax_preview.drawio](figures/design/syntax_preview.drawio.png)

可以看到解析的过程是从左往右逐字符对输入字符串进行解析的，当遇到语法单元时如果语法单元中不包含 **其他语法单元** 则直接将 **单元中的字符串** 传递给其 `callback` 函数进行处理并生成 **最终的字符串** ，否则的话需要先对语法单元进行 **递归解析** 后重复上述步骤。总之语法单元的 `callback` 函数输入是单元内字符串，输出是处理后的字符串，最终将处理后的字符串复制到 **输出缓冲区** 中。

> 当逐字符找到一个语法单元的 start 符号时，则会将剩下所有的字符串去匹配 stop 部分。

语法单元的数据结构如下：

```c
#define MX_SYNTAX_TYPE_SYMMETRIC 0  // 对称嵌套
#define MX_SYNTAX_TYPE_SEQUENTIAL 1 // 顺序嵌套

struct mx_syntax_cell
{
    mx_uint8_t type;    // 单元类型 MX_SYNTAX_*，对单元进行定界时使用顺序查找还是对称查找
    mx_bool_t snest;    // 是否支持语法嵌套，即单元内是否包含语法单元，如果设置为 ture 则会进行递归解析
    mx_bool_t sbreak;   // 语法单元是否支持被其他语法单元打断
    mx_string_pt start; // 语法单元起始符号，如 ${
    mx_string_pt stop;  // 语法单元结束符号，如 }
    /* 语法单元回调函数 */
    mx_string_pt (*callback) (mx_syntax_cell_pt pcell,	// 对应的语法单元
                              mx_string_pt ctx, 		// 语法单元内的字符串内容
                              mx_string_pt resbuf,		// 临时缓冲区，在回调函数中如果需要使用内存则可以用它
                              mx_usize_t bufsize);		// 临时缓冲区大小
};
```

- **对称查找** 和 **顺序查找**：指的是对语法单元的符号的查找规则：

![syntax_search_rule.drawio](figures/design/syntax_search_rule.drawio.png)

- **语法嵌套** 支持指的是语法单元中包含自身或其他语法单元，这种情况下需要递归调用语法解析器对子级单元进行解析。

- **语法单元支持打断** 指的是匹配到语法单元的 start 符号后，如果在 stop 符号匹配到之前遇到了其他的语法单元的 start-stop 符号，则视为找到该语法单元，需要注意的是除了被显性的语法单元打断，还可以被隐性的语法单元（空格、\0）打断，典型的应用有 `$hello"string"` 、`hello $var` 、`${$var}` 等。

- **回调函数** 返回的是一个字符串，即语法单元的处理结果，最后会被写到 **输出缓冲区中** ，整个语法解析最终输出的也就是这个输出缓冲区（字符串）。

语法单元解析器的使用功能步骤：

1. 创建一个 **语法单元** 数组，其中包含各种语法单元，位于这个数组越高前的语法单元则优先被解析，当循环匹配到一个语法单元时，则不会继续往下匹配，因此语法单元是有优先级关系的；
2. 将语法单元数组与需要处理的字符串传递给 `mx_syntax_cell_parser()`  函数，最终得到解析后的字符串。

语法单元优先级示例说明：

```c
/* syntax cells */
static mx_syntax_cell_t cells[] = {
    { .start = "${", .stop = "}", .sbreak = mx_false, ... },	// 规则 0
    { .start = "$(", .stop = ")", .sbreak = mx_false, ... },	// 规则 1
    { .start = "$", .stop = "?", .sbreak = mx_false, ... },		// 规则 2
    { .start = "$", .stop = " ", .sbreak = mx_true, ... },		// 规则 3
};
```

这里 `规则 3` 必须放到最后一个，因为对于 `"${var}"` 这样的字符串来说 `规则 3` 是匹配的（得到的内容是 `{var`），如果 `规则 3` 被优先匹配则其余的规则将不会被匹配。

### 缺陷

#### 缺陷 1（未解决）

在编写语法解析器、命令解析器时，没有关注 **段** 的概念，例如 `''`  或 `""` 是不可分割的，因此会有如下错误：

```shell
> echo $(echo you')')
# 错误的输出
you'')
# 正确的输出
you)
```

错误的原因是将 `')'` 当做 `$(` 的另一半，但其实它只是字符串，类似的问题在命令解析器中也有，例如：

```shell
if test 1 = 1; then echo ';fi'; fi
```

同样的也会将 `';fi'` 中的 `;fi` 当做 `if` 的另一半。

#### 缺陷 2（未解决）

对于命令的 `.end="done"` 这种情况的嵌套解析非常消耗性能，因为我需要遍历字符串中的每一个单词判断其是否为命令，并判断其 `.end` 是否为 `"done"` 。系统中命令的个数较少还行，如果命令个数较多则性能消耗更大。

#### 架构缺陷（未解决）

对于 bash 来说不需要太多的命令解析，因为它的思想是 **一切皆命令** ，例如 `while、do` 他们都是 **独立** 的命令，它们之所以能相互作用，全靠进程通信。

对于一个 bash 命令来说，如果内部不包含命令则不需要 **结束符** ，默认的结束符是 `\0` 或 `;` ：

```shell
echo hello there; echo elvis xu
#               ;              \0
```

如果内部包含命令，则需要结束符，因为一般都支持多条命令，无法以 `;` 作为结束符：

```shell
do echo hello; echo there; done
#						   结束符
```

对于命令间相互独立可以这样理解，以 `while、do` 为例：

```shell
while echo 1; echo 2; do echo 3; echo 4; done
# 首先 while 命令的结束符是 do；
# 然后将 `echo 1; echo 2` 作为 while 命令的参数并执行，然后阻塞
# 在 do 命令执行前 while 会一直处于阻塞状态；
# do 的结束符是 done，它会将 `echo 3; echo 4` 通过进程通信的方式发送给 while 进程；
# 此时 while 进程被唤醒，并根据前面执行的命令返回结果，决定是否执行 do 命令发过来的命令。
```

## 内存管理

### 架构设计

matrix 的内存架构由两个部分组成，分别是 **内存槽** 和 **分配器** ，前者主要负责对物理内存硬件进行描述和管理，后者是利用内存槽做进一步的分配算法设计。

![memory_arch.drawio](figures/design/memory_arch.drawio.png)

**内存槽** 确定硬件设备的内存空间大小和最基本的分配算法，如按块分配（块型内存）或按任意大小分配（平坦内存），此外内存槽对象还描述了内存硬件的一些特性，如大小、读写速度等。

**分配器** 则是基于内存槽的一种综合型、有针对性的内存分配算法，设计它的目的是充分利用内存资源，例如可以跨硬件设备分配内存等。

> 为什么不让内存槽只负责描述硬件属性并让分配器完全负责算法呢？这让设计的目的是为了分层实现，操作系统实现最基本的内存分配算法，而分配器则可以由用户根据实际的情况进行设计，如果内存槽没有内存管理算法的实现，只让分配器实现一块内存槽的所有算法，这显然是一种独占行为，这使得其他由用户编写的分配器无法使用被你占用的内存槽。

### 内存槽

内存槽用于记录所有可用的存储设备，它记录着该存储设备的 **空间大小** 和绑定的 **内存分配算法** ，此外还记录了内存的 **存储特性** ，用于提供给分配器做参考。用户可以直接通过内存槽进行内存分配，也可以自己实现 *分配器* 来管理内存。

虽然不同内存槽可能使用不同的内存分配算法，但是它们有统一的对外接口，通过这些接口可以实现分配、释放、获取总大小、获取可用空间大小等操作。

系统中的内存槽由一个固定的数组（slots）来记录，由于硬件设备的内存槽（无论是实体的还是虚拟的）数量不会很多，因此使用一个固定的数组可以提高整体性能，访问内存槽可以使用数组下标（id）来进行。

在挂载（mount）内存槽时是没有原子保护的，这意味着多个线程同时挂载内存槽是不安全的。由于内存槽的挂载一般是系统初始化阶段进行的，因此没有必要使用原子进行保护，这样可以提高性能。

> 注意：内存槽是一个虚拟概念，你可以将一个物理硬件划分为多个虚拟的内存槽挂载到系统中，每个内存槽的内存空间是连续的。

系统中的 `defslot` 默认会使用 0 号内存槽，被 *内核* 的对象分配器使用，defslot 的槽位目前设计是不能配置的，因此我们在注册新的内存槽到系统中，最好不要使用 0 号内存槽。不过 defslot 这个功能是可以关闭的，可在 Kconfig 中配置。

### 分配器

分配器的操作对象是 *内存槽* （一个或多个），在内存槽对应的内存管理算法的基础上进一步对分配的内存空间进行管理。

#### 对象分配器

对象分配器（object allotter）是一种块内存分配算法，它可以从内存槽中获取内存（大小可以不一但有一个最小值），并对它们进行管理，最后为不同的对象分配内存。

![allocator1_arch.drawio](figures/design/kernel_obj_allocator.drawio.png)

从上图中可以看到，对象分配器可以根据内存槽的情况分配不同大小的内存作为自身的 *内存池* ，对于块型内存槽来说，只要其分配的块大小不小于对象分配器设置的最小值即可；对于平坦型内存来说，会按照设置的最小值进行分配。

从内存槽分配得来的内存会作为分配器的 *池（pool）* 挂载到链表中，池的结构如下：

![object_allotter_pool.drawio](figures/design/object_allotter_pool.drawio.png)

```c
typedef struct
{
    struct
    {
        mx_dlist_t dlist;       // 链表
        mx_memslot_pt slot;     // 指向该池是从哪个 slot 分配得来的，用于池的释放操作
        mx_mmblock_t mmblock;	// 块内存算法
    } header;
    mx_uint8_t payload[];		// 实际可用的内存，被 mmblock 管理
} mx_allotto_pool_t, *mx_allotto_pool_pt;
```

- dlist：用于挂载到对应分配器的链表中；
- slot：用于指向该池是从哪个 slot 分配来的，释放时使用；
- mmblock：块内存算法，用于管理池子的 payload 空间。

在对象分配器的描述符中有 `freebase` 和 `fullbase` 两个链表指针，如果一个新分配的池对象挂载到 `freebase` 链表中，当用户需要分配对象时也是从 `freebase` 中分配，如果池中的 payload 内存分配完，便会将该池挂载到 `fullbase` 链表中。反过来，当一个挂载在 `fullbase` 链表中的池子里有人归还了对象内存，它也会重新回到 `freebase` 链表中。

> 注意：目前的设计缺陷是，释放对象时，由于不知道该对象是位于哪一个池，需要遍历 `freebase` 和 `fullbase` ，其时间复杂度是 $O_n$ ，后续可以使用 *树算法* 进行优化。

### mmblock

一种简单的块内存分配算法，将指定的内存空间划分为指定大小的块，每次分配只分配一块内存。这种算法可以有效避免 *外部碎片* 的产生，但是容易产生内部碎片。

算法的模型框图如下（图中只列出核心属性）：

![mmblock_arch.drawio](figures/design/mmblock_arch.drawio.png)

- end：指向块的结束位置而非被管理内存区域的结束地址；
- fpointer：如果块被释放，则该指针指向它，并且此块中会记录上一个被释放块的地址，形成单向链表；
- apointer：指向系统中从未被分配过的块（该指针指向的块的右侧都是没有被分配过的块），当该指针移动到被管理内存的末尾（end 属性）则表明系统中所有的块都被释放过，空闲的块都是挂入到了 fpointer 链表中。

该内存算法在使用时的注意事项：

1. 被管理的内存区域的起始地址必须是以 **CPU 位宽** 进行对齐的地址，如果不对齐则触发断言；
2. 块大小的设置必须是以 **CPU 位宽** 进行对齐，如果不对齐则算法会自动对齐；
3. 释放块时会自动 *非必要* 使用块首地址，内部会自动识别地址属于哪个块；
4. 同一个块被多次释放会导致算法崩溃。

### mmflat

平坦内存分配算法，以下是平坦内存分配算法模型框图：

![mmflat_overview.drawio](figures/design/mmflat_overview.drawio.png)

该内存管理模型分为 2 个部分，分别是 descriptor 和 element，其中 element 有由 head 和 payload 组成。所有的 element 按照相邻关系形成一个双向链表（list），该链表被 descriptor.base 指向，所有未被使用（noused）的 element 形成一个双向链表（flist），该链表被 descriptor.fbase 指向。

> 注意：链表 list 中的 element 在内存关系上必须是相邻关系。

如果一个 element 是被使用，则其 flist.prev 和 flist.next 为 null。

分配内存时，从 descriptor.fbase 链表上找合适的 element，如果 descriptor.fbase == null 则表示 memory region 中没有可用的空闲内存了，或者判断 descriptor.fsize == 0 是一样的道理。分配内存时需要检查 element.payload 的大小减去需要分配的大小，剩余的空间是否能够再创建一个 element，即 `payload_size - free_size >= (SIZEOF_HEAD + MX_CPU_BITWIDE_BYTE)`，否则将这个 element 都分配出去。

释放内存时，需要遍历 descriptor.base 链表，检查需要释放的地址是否位于其 payload 的地址空间内，如果在则需要标记该 element 为 noused，同时还需要检查该 element 的相邻 element 是否为 noused，如果是则需要合并。

## 设备驱动

matrix 系统中，设备驱动结构从宏观上分为两种模式：直接模式、间接模式。

一个具体的设备被抽象为 driver 和 device 两个部分，其中 driver 负责实现设备的具体的行为逻辑，而 device 则是设备的物理信息。

用户层对设备进行操作时，使用统一的操作接口：open/close/read/write/ctrl 。

### 直接模式

在直接模式下，一个设备只需要由一个 device 对象进行抽象，device 需要直接实现 ops 操作函数

直接模式调用示意图：

![driver_overview.drawio](./figures/design/driver_overview.drawio.png)

直接模式适用于比较简单的设备，且驱动的复用性不高，硬件系统中只存在一个这样的设备时，可以考虑使用直接模式注册驱动。

### 间接模式

在间接模式下，一个设备需要由 driver 和 device 两个部分组成，它们之间通过自动匹配的方式进行 linkup ，当向系统注册 driver 或 device 时，系统会根据名称进行匹配，并调用匹配事件。

驱动匹配示意图：

![driver_match.drawio](figures/design/driver_match.drawio.png)

可以看出无论是哪一方先注册成功，系统都会进行匹配操作，试图在对方集合中找到与之匹配的对象，找到之后便会调用 driver 中的 events->onlinkup 事件，同样的当任意一方从系统中移除时，之间建立好的连接也会被断开，并调用 events->onlinkdown 事件。

间接模式调用示意图：

![driver_indirect_call.drawio](figures/design/driver_indirect_call.drawio.png)

### 代码实现

系统中所有的 dirver 都挂到 `drvbase` 链上。

系统中 device 分为三个链：

- 直接模式的 device 挂到 `ddevbase` 链上；
- 间接模式的 device（未匹配）挂到 `ndevbase` 链上；
- 间接模式的 device（已匹配）挂到 `driver->devbase` 链上。

需要对上述链进行操作时统一使用 `glbmutex` 锁进行保护。

对于 device 的 open/close/read/write/ctrl 操作，有单独的锁 `device->mutex` 进行保护，其中 open/close/ctrl 操作是整个过程受保护的，而 read/write 只有局部被保护，这样设计的目的是允许并发读写，如果希望设备的读写操作互斥，则自行添加互斥锁。

### 备忘录

- 系统中不应该存在同名的 driver 或者 device ，系统并没有检查重名，因为这样耗费资源。既然如此在挂载 driver 时也不怕多个 driver 去匹配同一个 device 了（这本身就是不合理的）；
- 之所以将 device 的 name 和 drvname 放到 mx_device_data_t 结构体中，是为了统一系统对设备信息的解析，因为后面可能考虑添加类似于设备树支持，mx_device_data_t 可以存放整个数据结构。

## 内核进程

kprocess 可以用于加载 elf 文件到系统内核地址空间中运行，取名内核进程有点名不符其实，因为 kprocess 暂时不支持进程相关的功能，例如进程 ID、线程继承等功能，这是因为如果要实现这一套机制，系统架构会变得相当复杂，所以关于进程的内容，后面会放到用户态去实现。

kprocess 目前可以做的就是加载 elf 程序到指定的地址空间运行，在 elf 程序中用户可以创建独立的线程并实现自身的业务，这一点非常有用，例如可以实现远程升级。

![kprocess_overview.drawio](figures/design/kprocess_overview.drawio.png)

内核加载 elf 运行的步骤如下：

1. 读取并解析 elf 文件；
2. 统计 elf 文件中包含 A属性的节大小，并分配内存；
3. 加载 elf 文件中包含 A 属性的节到内存中；
4. 根据重定位表对 elf 进行重定位；
5. 清理 elf 的 .bss 节；
6. 系统创建一个优先级较高的线程（需要比 elf 程序中创建的线程优先级都要高）去执行 elf 的入口函数。

### 应用程序文件类型

应用程序可以编译成以下几种格式类型：

- `gcc -r` ：将 app 编译成重定位文件（**REL**）
  这种方式编译出来的目标文件仍然是一个重定位文件 .o，它将多个 .o 文件合并成一个 .o 文件，所有引用符号的位置都是 “空白“ 需要根据重定位表进行修复，修复过程类似于静态链接器的工作，需要对不同架构的不同指令进行修复，实现起来比较繁琐，具体的重定位方法需要查看相应架构的 ABI 文档（例如 [aaelf64.pdf](https://github.com/ARM-software/abi-aa/blob/main/aaelf64/aaelf64.rst)）。
- `gcc -nostdlib -shared -fPIC` ：将 app 编译成共享目标文件（**DYN**）
  这种方式编译出来的目标文件是一个共享文件 .so，所有的符号引用都是使用间接方式引用，即通过 PLT 和 GOT 表进行，需要注意的是 GOT 表需要修复才能使用，修复方式与动态链接器相同，且不需要关心具体指令架构，实现起来比较简单，当然具体的修复方式还是需要参见相应架构的 ABI 文档（例如 [aaelf64.pdf](https://github.com/ARM-software/abi-aa/blob/main/aaelf64/aaelf64.rst)）。
- `-nostdlib -fPIE` ：将 app 编译成可执行文件（**EXEC**）
  这种方式编译出来的目标文件是一个可执行文件 .out，所有的函数符号都使用 veneer 进行调用，因此不需要重定位修复，而部分全局变量（extern 方式）的使用是通过 GOT 表中转，但与 .so 文件不同的是这个 .got 表中的值不是 “空的”，但如果加载位置与编译时指定的位置不同，则还是需要修复 GOT 表后才能使用，修复方式与动态链接器相同，具体的修复方式还是需要参见相应架构的 ABI 文档（例如 [aaelf64.pdf](https://github.com/ARM-software/abi-aa/blob/main/aaelf64/aaelf64.rst)）。

这里我左思右想，还是决定使用 DYN 的方式，我们知道 EXEC 与 DYN 的区别只在于函数符号的引用方式，变量的引用方式都都一样，而 EXEC 相对于 DYN 更简单，因为函数不需要修复，此外还有一点小小的区别是 DYN 允许未定义的符号出现，因此从灵活性上来看 DYN 更灵活，代价是所有的函数符号都需要修复。

为什么或 DYN 灵活尼？因为它的函数符号可以重定位，且支持未定义的符号，这可能提高应用程序的兼容性，或者实现一些特殊的操作。例如同一个应用程序希望在不同版本的操作系统上运行，这意味着需要对所有变量和函数的引用位置进行重定位修复。再例如我希望实现应用程序之间也能形成依赖运行，那么就需要支持未定义符号的支持。

> 备注：早期已经实现了 REL 方式。

### 内核进程框架

Matrix 系统从架构层面是支持加载任何文件类型的应用程序，原因在于不同类型的目标文件类型的重定位类型是不交叉的。内核进程框架如下：

![kprocess_code_arch.drawio](figures/design/kprocess_code_arch.drawio.png)

其中具体的重定位方法需要因不同架构而异，因此不同架构有不同的实现，elfloader 会传递 3 个参数给 arch/xxx/abi 内的实现（mx_elfloader_relx_repair）：

- type：指定重定位类型，不同架构的 abi 文档会给出这些类型以及对应的修复方法，这些方法通常分为静态、动态重定位；
- repaddr：指定待修复的内存位置，如果是静态重定位则这个地址是一条指令，我们需要修复指令中的立即数部分，如果是动态重定位则这个地址指向 GOT 表的一个条目，我们只需要将 symaddr 填入该条目即可；
- symaddr：被引用符号实际加载的地址，使用该值对 repaddr 指向的内容进行修复。

### 内核符号存放位置

内核的导出符号可以存放到 KAPP 中，也可以存放在内核镜像中，不同的实现方式有不同优劣性：

- 将内核的所有导出符号与 KAPP 一同编译：
  - **好处**：重定位表项可以直接指向这些符号，提升内核加载 APP 时的修复速度（在 DYN 类型的文件中，已定义的全局符号仍然需要修复）；
  - **坏处 1**：内核只要发生一点改动导致符号地址变动，那么 APP 程序也需要重新编译；
  - **坏处 2**：内核的导出符号表占用 KAPP 的大小；
  - **实现方式**：将内核符号导入到 .lds 文件中，然后随着 KAPP 一起编译，这种方式的缺点是内核中所有的符号都会记录到 KAPP 中，哪怕有些符号 KAPP 并不会用到；
- 将内核的所有导出符号存入内核镜像中（这种方式 KAPP 必须是 DYN 类型才能允许出现未定义符号）：
  - **好处 1**：内核的微小变动导致符号地址发生变化时，只要功能逻辑没有变化，则无需重新编译 APP 程序仍可运行；
  - **好处 2**：KAPP 中不包含内核的镜像的符号信息，因此体积会变小；
  - **坏处**：APP 程序的重定位项无法直接指向内核的符号，因此只能通过符号名来检索修复，加载时的修复速度大打折扣，当然可以考虑使用 **延迟绑定** 技术，但是速度仍然不尽人意；
  - **实现方式**：==暂时还没有好的想法==；

这两种方式各有各的好处，个人偏向第二种，但是成年人嘛当然是全都要！因此这两种方式都实现，在编译时指定使用哪种方式即可。

menuconfig 的变量 `MXSETUP_KAPP_INTEGRATE_SYM` 用于选择将内核符号加载到什么位置。

### KAPP 标签

在编译 Kernel APP 时内核默认会将一些信息编译到 KAPP 中，这些信息被称为标签信息，用于辅助 elfloader 的加载工作。标签数据定义在文件 `kprocess/kapp/label.c` 中，因此在编译 KAPP 时需要包含改文件（内核已经做好相关工作了），否则编译出的 elf 文件无法被 kprocess 的 elfloader 加载。

KAPP 标签信息必须存放在 `.kapp.label` 节中才能被 elfloader 正确访问。目前标签数据仅包含魔数信息，用于 elfloader 的校验，后期 KAPP 的形态（到底是 DYN 还是 EXEC 类型）稳定后可以考虑将一些字段放入其中加速 elfloader 的加载工作。

文件夹 `kprocess/kapp` 中的内容除了 label.c 外，后续还可以添加一些内容，只要向该文件夹中添加内容就会被一同编译到 KAPP 中。

### ELFloader

#### 加载流程

ELFloader 具备平台通用性，因此它的加载流程适合所有的架构系统，它主要的工作内容如下：

1. 解析 elf 文件，判断文件是否合法；
2. 读取 `.kapp.label` 节，检查 Magic 字段以及完成一些特殊的操作；
3. 将 elf 文件中需要加载的内容复制到指定位置，不同类型的 KAPP 的复制方式不同（可以是按节或按段）；
4. 进行重定位修复，需要调用架构相关的修复函数；
5. 清零 .bss 节（段）；
6. 返回 elf 程序的起始运行地址，即 main 函数。

在加载时需要知道 KAPP 镜像的 *最小运行时地址* ，以方便计算相对偏移量，这时我们不能使用 KAPP 编译时使用的 MXSETUP_KAPP_BASEADDR 宏的值，这是因为不同的 KAPP 在编译时可能使用不同的值。目前是使用 elf 节头表 1 所指定的运行时地址作为最小运行时地址，后续优化可以将该值记录到 label 结构体中。

#### 布局及符号

不管 elf 文件是什么类型，它的组织结构必须如图所示：

![kapp_layout.drawio](figures/design/kapp_layout.drawio.png)

图中包含的固定符号有：

- MXSETUP_KAPP_BASEADDR：KAPP 镜像的最小运行地址（并非镜像入口地址），所有的节的运行时地址都必须大于等于该地址；
- __kdata_start：.data 段的起始地址；
- __kdata_end：.data 段的结束地址；
- __kbss_start：.bss 段的起始地址；
- __kbss_end：.bss 段的结束地址。

在 ARM64 架构中由于编译器会使用 adrp 指令进行相对地址跳转，例如：
```assembly
adrp	x16, 40000		; PC 当前的值向下做 4K 对齐，即清零 PC 的低 12 bits
ldr	x17, [x16, #376]	; x17 的值是相对于 4K 对齐的地址偏移 376
```

这就要求代码加载时必须按照 4K 对齐进行，因此不同架构可能有不同的内存对齐要求，这就需要内核在为 KAPP 分配内存地址时根据 MXSETUP_KAPP_LOAD_ALIGN 来进行（ARM64 架构该值设置为 4096）。

> 注意：目前这种实现方式要求 elf 中必须包含 .symtab 节表才能被 elfloader 正确加载，.symbol 节的体积较大去掉它是比较合理的选择，这一点后续需要优化。如果移除了 .symbol 节，那么上述符号可以放到 `.kapp.label` 结构体中。

#### DYN 类型

将 Kernel APP 编译成动态链接库（DYN）类型的目标文件，具有较大的灵活性，这是因为它允许在编译时存在 *未定义* 的符号，这样 Matrix 的动态链接器就可以实现一些特殊的功能（例如动态绑定符号等），这也是内核主流的 KAPP 类型。

KAPP 分配内存大小计算：DYN 类型的程序严格按照上述布局进行，因此只需要计算 `__kbss_end - MXSETUP_KAPP_BASEADDR` 即可得出 KAPP 所需分配的内存大小。需要注意的是静态链接器会自动生成一些节并 “随机地” 插入到 `.bss` 节的前面，而这些节可能是 matrix elfloader 不需要的，因此在链接脚本中需要手动指定这些节的位置，将其放置到 `.bss` 节的后面。

KAPP 加载方式：同计算 KAPP 大小时一样，我们只需要将 `MXSETUP_KAPP_BASEADDR ~ __kbss_end` 之间的连续内容复制到指定的内存地址即可。

> 注意：这里的 `MXSETUP_KAPP_BASEADDR` 不能直接使用，原因前面有介绍，在 DYN 类型的程序中是通过简单的获取 shdr[1].addr 的值得到，所以这里默认 elf 节的运行地址是从小到大排布的，至少目前 GCC 是这样做到。

## 文件系统

文件系统整体框图如下：

![fs_overview.drawio](figures/design/fs_overview.drawio.png)

## 遗留问题

### 本地中断万能化

目前内核中的代码存在大量使用 CPU 本地操作来保证原子操作，这都是有问题的。在单核系统中这样做无可厚非，是一点问题都没有的，但是在多和系统中，关闭本地 CPU 中断仍然是不安全的，需要原子锁来保证多核 CPU 下的安全性。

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

# 多核系统前瞻

目前系统是按照单核结构来写的，但是需要为多核的迁移做一些准备。

## 线程调度

不同核心的线程调度表互不关联，在插入新的线程时，插入器根据核心负载情况，选择将其插入到较为空闲的核心上，例如插入一个优先级为 3 的线程，那么插入器会遍历所有核心上，优先级为 3 的链上，谁的比较少就插到谁的链上。为空闲的核心上，例如插入一个优先级为 3 的线程，那么插入器会遍历所有核心上，优先级为 3 的链上，谁的比较少就插到谁的链上。