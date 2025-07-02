# Cortex-M4 移植记录

本文主要记录 Matrix 操作系统移植到 Cortex-M4 内核架构的过程，使用 STM32F407VGT6 核心板作为运行测试平台，开发环境为 Keil MDK v5.30，编译工具链为 ARM Compiler 6。

关于 Cortex-M4 内核的相关内容参考文档为： Cortex®-M4 programming manual。

## 内存布局

### Flash 启动

通过链接脚本控制内存布局如下（从  FLASH 启动）：

![cortexm4_code_layout.drawio](figures/cortexm4_port/cortexm4_code_layout.drawio.png)

如果从 Flash 启动，启动时则需要将 `.data` 节的内容从 Flash 上复制到 RAM 中，通过链接脚本可以控制 `.data` 节的 **Load-Region** 和 **Execution-Region** 地址，在程序中可以使用链接器导出的符号来确定 `.data` 节的 Flash 和 RAM 位置：

```c
// Load-Region 起始地址（FLASH）
const mx_void_pt __data_start_flash = (mx_void_pt)&Load$$RW_IRAM1$$RW$$Base;
// Load-Region 结束地址（FLASH）
const mx_void_pt __data_end_flash = (mx_void_pt)&Load$$RW_IRAM1$$RW$$Limit;

// Execution-Region 起始地址（RAM）
const mx_void_pt __data_start = (mx_void_pt)&Image$$RW_IRAM1$$RW$$Base;
// Execution-Region 结束地址（RAM）
const mx_void_pt __data_end = (mx_void_pt)&Image$$RW_IRAM1$$RW$$Limit;
```

图中的 `stack for boot` 是系统启动时的 SP 指针位置，这个区域在系统第一个线程启动前是有用的但是启动后就没有用了，因此我将其纳入到 Heap 空间中。

> ==目前存在的布局问题==：由于栈区域的定义为 `AREA   STACK, READWRITE, ALIGN=3` ，这导致栈不是一个 .bss 节从而占用 Flash 空间，如果将其改为 `AREA   STACK, NOINIT, READWRITE, ALIGN=3` 确实会将其改为 .bss 节，也不占用 Flash 空间了，但是程序不能正常工作，暂时不知道是什么原因。

图中所有的符号，除了在程序中定义（如 `__start、__stack_start`），其他的都是由链接器自动生成的，并且由 `board.c` 文件统一管理。链接脚本文件为 `board\stm32\f4\core\link.lds.meta.S` 。

从 Flash 中加载代码时必须在 Menuconfig 中启用 `Copy .data to RAM` 功能，同时指定 Load-Region 和 Execute-Region 的位置和大小，具体根据芯片的资源而定。

### RAM 启动

RAM 启动时的内存布局则比较简单，`.data .bss STACK` 的位置顺延即可，并且启动时不需要复制 `.data` 节到 RAM 中了，因为它们本来就在 RAM 中。

从 RAM 中运行代码时必须在 Menuconfig 中关闭 `Copy .data to RAM` 功能，同时指定 Load-Region 为 RAM 地址空间。

## 启动及中断

Cortex-M4 的规定中断向量表固定存放在 0x00000000 位置，其中包含了各种中断的入口地址，因此在链接脚本中需要将其放置到 0x00000000 处，但是 STM32 会自动将 0x08000000（根据 boot 引脚配置）映射到 0x00000000 的位置，因此我们就将链接脚本的向量表位置固定在 0x08000000（这种情况下其实指不指定都没问题）。

STM32 提供了 2 个 Pin-Straping 引脚用于指定将何处地址映射到 0x00000000 处：

| BOOT0 | BOOT1 | 启动模式       | 映射的存储器地址           | 典型用途                                   |
| :---- | :---- | :------------- | :------------------------- | :----------------------------------------- |
| 0     | X     | 主 Flash 启动  | `0x08000000`（Flash）      | 常规用户程序（最常见模式）                 |
| 1     | 0     | 系统存储器启动 | `0x1FFF0000`（Bootloader） | 通过内置 Bootloader 烧录程序（如串口下载） |
| 1     | 1     | SRAM 启动      | `0x20000000`（SRAM）       | 调试或临时运行代码（掉电丢失）             |

> 没有办法直接将代码下载到外部存储器（如 QSPI-FLASH）运行，可以通过在 **主 Flash 存储器** 烧写一个 Bootloader ，启动后跳转到指定外部存储器位置运行，同时指定中断向量表 `SCB->VTOR` 位置位于外部存储器。

为了让内核代码支持由 Bootloder 加载运行，在启动代码处增加 `SCB->VTOR` 的修改代码，这样 Bootloader 加载内核代码并跳转运行后，自己不需要修改 `SCB->VTOR` ，由内核自行修改。

关于 NVIC 中断相关配置部分需要放到 `board.c` ，虽然 NVIC 是 Cortex-M4 的一部分，但是具体的芯片实现还是有所差异，例如 **抢占优先级和子优先级** 占用的 bit 数是不同厂商自己定于的（AIRCR.PRIGROUP 字段，STM32F4 系列它们分别是 4 bits）。

## 启动代码

Cortex-M4 的启动还算比较简单，Vectors 表中存有上电复位的入口地址 `__start`、栈地址 `__stack_start` ，`__start` 符号位于 `arch\arm\cortex-m4\start.S` 文件中，在该函数的主要工作如下：

1. 清理 .bss 节的内容；
2. 将 .data 节的数据从 FLASH 复制到 RAM 中；
3. 跳转到 mxboot 函数中运行。

这里需要注意一点，那就是在汇编中无法访问链接器导出的符号，如 `Image$$、Load$$` 等，因此步骤 1 和步骤 2 都是使用 C 代码完成的。

另外由于 ARMCompiler 6 默认会对 `.data(RW)` 的数据进行压缩，因此我们还需要添加链接器选项 `--datacompressor off` 禁用链接器的数据压缩功能，具体内容见 `questions.md` 文档。

## 线程调度

### 线程栈

Cortex-M4 架构的 CPU 在进入中断时会自动保存一些变量，内容如下：

![image-20240410110927794](figures/cortexm4_port/image-20240410110927794.png)

在代码中只考虑了 without floating-point 的情况下，因此只会压入 { xPSR PC LR R11 R3 R2 R1 R0 } 共计 8 个寄存器。针对这种情况，设计了如下的栈结构：

![cortexm4_thread_stack_layout](figures/cortexm4_port/cortexm4_thread_stack_layout.drawio.png)

这样设计是为了在非中断环境下（mx_thread_switch）切换中断环境下（mx_thread_switch_interrupt）保存的上下文。

EXC_RETURN 中断返回时需要用的值，它并不是一个地址，而是一个指示，告诉 CPU 中断返回后处理器应该处于什么状态，SP 的后备存储器是 MSP 还是 PSP。在中断中需要返回时，只需要将 EXC_RETURN 值赋值给 PC 即可。

上图中，PC 保存的是线程被中断的地址，而不是 LR！

### 禁止生成浮点指令

由于目前线程栈帧结构是 `without floating-point` 模式下的，因此浮点运算需要使用软件模拟而不是使用硬件浮点，需要对编译器参数进行如下设置。

以下设置会生成硬件浮点运算：

```shell
export CFLAGS		:= -xc -std=c99 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -c	\
					   -fno-rtti -funsigned-char -fshort-enums -fshort-wchar -gdwarf-4 -ffunction-sections -w	\
					   -DSTM32F407xx -DUSE_STDPERIPH_DRIVER -MD -O0 -g
export SFLAGS		:= --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard -masm=auto  -Wa,armasm,--diag_suppress=A1950W -c	\
					   -gdwarf-4 -Wa,armasm,--pd,"STM32F407xx SETA 1" -O0 -g
export LFLAGS		:= --cpu=Cortex-M4.fp.sp --strict --scatter "$(BOARDPATH)/link.lds"	\
					   --datacompressor off --summary_stderr --info summarysizes --map --load_addr_map_info --xref --callgraph --symbols	\
					   --info sizes --info totals --info unused --info veneers	\
					   --list "$(OUTPUT)/$(TARGET).map"
```

以下设置会生成软件浮点运算：

```shell
export CFLAGS		:= -xc -std=c99 --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=none -mfloat-abi=soft -c	\
					   -fno-rtti -funsigned-char -fshort-enums -fshort-wchar -gdwarf-4 -ffunction-sections -w	\
					   -DSTM32F407xx -DUSE_STDPERIPH_DRIVER -MD -O0 -g
export SFLAGS		:= --target=arm-arm-none-eabi -mcpu=cortex-m4 -mfpu=none -mfloat-abi=soft -masm=auto  -Wa,armasm,--diag_suppress=A1950W -c	\
					   -gdwarf-4 -Wa,armasm,--pd,"STM32F407xx SETA 1" -O0 -g
export LFLAGS		:= --cpu=Cortex-M4.fp.sp --strict --scatter "$(BOARDPATH)/link.lds"	\
					   --datacompressor off --summary_stderr --info summarysizes --map --load_addr_map_info --xref --callgraph --symbols	\
					   --info sizes --info totals --info unused --info veneers --fpu=SoftVFP	\
					   --list "$(OUTPUT)/$(TARGET).map"
```

关键的设置如下：

```shell
# 编译器参数
-mfpu=none -mfloat-abi=soft
# 链接器参数
--fpu=SoftVFP
```

### ~~mx_thread_switch(from,to)~~

> 20241220：目前该函数已被删除，原因下文中说明。

该函数用于非中断环境下的上下文切换，该函数的 2 个参数分别保存了当前线程和目标线程的 `stack bottom` 地址，而通过该地址可以获取到 `stack top` 的地址，因此就可以做到上图中将 context 分别保存到 stack bottom 和 stack top 两个位置。

在非中断情况下保存上下文时，EXC_RETURN 的默认值为 `0xFFFFFFF9` 即 CPU 模式为 THREAD，SP 使用 PSP 作为后备存储器。寄存器 LR 中保存的就是线程被打断的地址，因此我们需要将寄存器 LR 中的值保存到栈的 PC 位置，而 LR 的值就无所谓了，因为线程在调用 mx_thread_switch 前自己会保存好 LR 的值。

在非中断情况下切换上下文时，只需要将栈中保存的所有上下文恢复到寄存器中，最后将栈中的 PC 值赋值给 PC 寄存器即可实现切换。

> 注意：如果 mx_thread_switch 恢复的线程栈是由中断保存的话，那么栈中 PC 的值的 bit[0] 会是 0，如果直接将其赋值给 PC 会将 PSR.T 位写 0 从而引发 HardFault，因此我们需要手动将其 bit[0] 改为 1 。

### mx_thread_switch_interrupt(context,from,to)

该函数用于在中断环境下切换上下文，其中 context 是上下文的地址，这个值是在中断处理函数中被传入的，因为中断触发时寄存器是这样保存的：

![interrupt_context_save.drawio](figures/cortexm4_port/interrupt_context_save.drawio.png)

触发中断后会进入 vector_irq 函数中（在中断向量表中定义），进入 vector_irq 后便会对 R4... 等寄存器进行压栈保存，如果调用 mx_thread_switch_interrupt 函数，便会将此时的 sp top 传递给 mx_thread_switch_interrupt 函数（通过 context 参数）并由其复制到 sp bottom 中。

其实在 vector_irq 中可以直接将 R4... 等寄存器保存到 sp bottom 中，这个以后有时间再优化吧。

> 注意：如果使用 mx_thread_switch 函数保存的上下文，其栈中的 PC 值的 bit[0] 是 1，并且栈中的 PSR.T 位可能为 0，这时我们就需要判断一下，如果栈 PC[0] == 1，就需要将其变为 0，并将栈中的 PSR.T 设置 1。
>
> 这个问题在 `questions.md` 文档中有记录。

### 解决非中断线程调度问题

我在移植 Cortex-M4 之前就知道 **非中断线程调度** 通常的做法是利用 PENDSV 中断进行，但是我还是坚持使用 ARMv8 的那种方式来实现了，可以不需要 PENDSV 中断即可完成线程切换，但是存在一个致命的问题，那就是 Cortex-M4 这个架构如果不利用中断来切换上下文是没法在 **调度的一瞬间实现中断的打开或关闭** 的，我先前的做法是先打开中断，然后再将目标线程的中断状态信息写回到 PRIVMASK 寄存器中，这就导致了一个中断空档期，就是在上下文恢复的这一段时间，中断处于打开状态，此时如果有中断进来并触发调度，就会破坏上下文内容。因此只能走别人的老路使用 PENDSV 进行 **非中断上下文切换** 。

为了适应这种情况，操作系统代码做了一些改变，就是将 `thread.c` 文件中的 `mx_thread_schedule()` 函数变成虚函数，因为这里面的逻辑我们不再需要，我们现在需要这个函数中触发 PENDSV 中断即可，因此新实现的函数如下：

```c
void mx_thread_schedule ()
{
    /* record the CPU interrupt state */
    mx_usize_t istate = mx_interrupt_disable_nest();
    /* trigger PENDSV interrupt */
    SCB->ICSR |= SCB_ICSR_PENDSVSET_Msk;
    /* force enable interrupt for PENDSV */
    mx_interrupt_enable();
    /* recover CPU interrup state */
    mx_interrupt_enable_nest(istate);
}
```

在这个函数中做所以使用 `mx_interrupt_disable_nest` 和 `mx_interrupt_enable_nest` 函数是因为 `mx_thread_schedule` 这个函数需要支持中断嵌套，而切换需要中断，因此还需要使用 `mx_interrupt_enable` 将中断强制打开，以便 PENDSV 的中断处理函数可以被正常的调用。

在 PENDSV 的中断处理函数只需要调用 `mx_thread_schedule_interrupt` 函数即可完成 **非中断线程调度** 任务。

### PendSV 优先级过低产生错误

线程挂起函数 `mx_thread_suspend()` 由于使用了 PendSV 形式的 *非中断上下文切换* ，由于 **准备阶段（设置线程状态）** 到真正的线程调度之间需要打开一次中断（目的是让 PendSV 可以正常触发），此时如果 PendSV 的硬件中断优先级过低，则会被其他中断抢占。

![pendsv异常情况.drawio](figures/cortexm4_port/pendsv异常情况.drawio.png)

这是一个串口中断通过 *信号量* 唤醒线程的例子，串口有数据会通过信号量通知线程并唤醒它，线程读取串口如果无数据则进入等待信号量的睡眠状态。在这个例子里，我设置串口的硬件中断优先级为 0，PendSV 的硬件中断优先级为 1。

硬件中断队列是一个硬件抽象，这里需要知道一点，即使关闭了本地 CPU 中断，外设中断仍然可以触发，触发后会将其对应的标志位置位，当 CPU 本地中断打开后则会根据这些标志位知道之前有哪些中断被触发了，因此这里会有一个优先级的问题，及多个标志位同时置位，CPU 要先执行哪一个，这个优先级就是通过中断控制器设置的，一般数字越低则优先级越高，因此 0 的优先级高于 1 。

当串口中断速度过快时，即在触发 PendSV 并打开本地中断之前，又来了一个串口中断，则在打开中断的一瞬间会先执行串口中断而不是 PendSV 中断，这就导致一个 Block 状态的线程（准备阶段设置的）被多次调度。

目前解决方法是将 PendSV 中断的优先级设置为最高（0），其他外设中的优先级不能超过它，也就是说 0 优先级只能给 PendSV 使用。后续的解决方案是看能不能将 `mx_thread_suspend()` *准备阶段* 的工作放到线程切换函数中实施，因为那里面又会把中断关闭。
