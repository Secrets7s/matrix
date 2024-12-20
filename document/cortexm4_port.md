# Cortex-M4 移植记录

本文主要记录 Matrix 操作系统移植到 Cortex-M4 内核架构的过程，使用 STM32F407VGT6 核心板作为运行测试平台，开发环境为 Keil MDK v5.30，编译工具链为 ARM Compiler 6。

关于 Cortex-M4 内核的相关内容参考文档为： Cortex®-M4 programming manual。

## 内存布局

通过链接脚本控制内存布局如下：

![cortexm4_code_layout.drawio](figures/cortexm4_port/cortexm4_code_layout.drawio.png)

要注意的是 .data 节的 `load region` 和 `execution region` 是不同的，而 `execution region` 是在 RAM 中的，因此在启动时需要手动将其从 FLASH 复制到 RAM 中。

图中的 `stack for boot` 是系统启动时的 SP 指针位置，这个区域在系统第一个线程启动前是有用的但是启动后就没有用了，因此我将其纳入到 heap 空间中。

链接脚本文件为 `board\stm32\f4\core\link.sct.meta.S` 。

> 注意：图中 `heap range` 的 heap end 部分的计算方式有误，ac6 的 Image$$xxx$$Limit 符号只能表示此 execute region 的实际大小，并不是理论大小，暂时还不知道如何获取理论大小。

## 中断向量表

Cortex-M4 的中断向量表固定存放在 0x08000000 位置，其中包含了各种中断的入口地址，因此在链接脚本中需要将其放置到 0x08000000 处。

中断向量表内容见 `arch\arm\cortex-m4\vector.S` 文件。

## 启动代码

Cortex-M4 的启动还算比较简单，Vectors 表中存有上电复位的入口地址 _start，该函数位于 `arch\arm\cortex-m4\start.S` 文件中，在该函数中主要做了以下 3 件事情：

1. 清理 .bss 节的内容；
2. 将 .data 节的数据从 FLASH 复制到 RAM 中；
3. 跳转到 mxboot 函数中运行。

这里需要注意一点，那就是在汇编中无法访问链接器导出的符号，如 Image$$、Load$$ 等，因此步骤 1 和步骤 2 都是使用 c 代码完成的。

另外由于 ARMCompiler 6 默认会对 .data 的数据进行压缩，因此我们还需要添加链接器选项 `--datacompressor off` ，具体内容见 `questions.md` 文档。

## Console 输出适配

这方面的内容比较简单，只要向系统注册一个串口设备，并在 menuconfig 中将 `System Configuration -> Device Name for System Console` 的值设置成注册的串口名即可。

## 线程调度

### 线程栈

Cortex-M4 架构的 CPU 在进入中断时会自动保存一些变量，内容如下：

![image-20240410110927794](figures/cortexm4_port/image-20240410110927794.png)

在代码中只考虑了 without floating-point 的情况下，因此只会压入 { xPSR PC LR R11 R3 R2 R1 R0 } 共计 8 个寄存器。针对这种情况，设计了如下的栈结构：

![cortexm4_thread_stack_layout](figures/cortexm4_port/cortexm4_thread_stack_layout.drawio.png)

这样设计是为了在非中断环境下（mx_thread_switch）切换中断环境下（mx_thread_switch_interrupt）保存的上下文。

EXC_RETURN 中断返回时需要用的值，它并不是一个地址，而是一个指示，告诉 CPU 中断返回后处理器应该处于什么状态，SP 的后备存储器是 MSP 还是 PSP。在中断中需要返回时，只需要将 EXC_RETURN 值赋值给 PC 即可。

上图中，PC 保存的是线程被中断的地址，而不是 LR！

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
