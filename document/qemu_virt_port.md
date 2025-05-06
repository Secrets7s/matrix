# QEMU-Virt 移植记录

本文主要记录 Matrix 操作系统移植到 QEMU-Virt (ARMv8) 的过程，配置环境为：

- 操作系统：Ubuntu 24.02 ；
- 工具链：aarch64-none-linux-gnu-gcc ；
- IDE：VSCode 。

## 内存布局

Qemu Virt 开发板资源：

- Flash memory starts at address 0x0000_0000 ；
- RAM starts at 0x4000_0000 。

通过链接脚本控制内存布局如下：

![memory_space.drawio](figures/qemu_virt_port/memory_space.drawio.png)

- **SVMA Table**：用于 MMU 架构，目前用于存储一级页表；
- **stack for bring up**：用于系统启动时的栈，系统正常调度后该区域不会被使用。如果系统没有启用 MMU 则 stack for bring up(before mmu) 的栈空间则不需要； 
- **__heap_start** 必须是 4K 对齐，因为 MMU 的每一个页表项的映射必须是 4K 对齐的物理地址。

> 由于 QEMU-VIRT 的内存比较固定，因此没有在 Kconfig 中做灵活配置。

## 启动

### 入口地址

查阅了 [qemu-virt](https://qemu-project.gitlab.io/qemu/system/arm/virt.html) 官方文档以及其设备树文件，并没有发现其启动地址，但是我知道它是从 0x40080000 处运行。可能是因为 Linux ARM64 通常使用 0x40080000 启动吧。因此我们需要将启动代码 __start 放置到 0x40080000 处。

使用以下命令可以将 .bin 文件加载到 0x40080000 处并运行：

```shell
qemu-system-aarch64 -cpu max -M virt,gic-version=3 -kernel ./build/matrix.bin -nographic
```

这里 `-cpu max` 指的是启用 ARMv8 的所有特性，主要目的是为了支持 `swp` 原子交换指令，以实现原子操作。

### 堆栈指针

如果开启 MMU 则系统编译在 0xffff00080000 处，启动代码使用的是相对地址运行（ARMv8 的大部分指令都是以相对地址进行运行的），这也是为什么启用 MMU 前后，使用不同栈的原因：

```asm
__start:
    ldr x0, =system_vectors
    msr vbar_el1, x0
	/* 开启 MMU 前设置 SP */
    msr spsel, #1
    adr x0, __start
    mov sp, x0
	/*
	 * 开启 MMU 的代码
	 */
	/* 开启 MMU 后设置 SP */
	msr spsel, #1
    ldr x0, =__stack_base
    mov sp, x0
```

仔细观察可以发现，开启 MMU 前使用 `adr x0, __start` 指令获取栈地址，这是因为此时 `__stack_base` 符号值为 0xffff00080000 ，如果直接将该值赋值给 SP ，则函数调用时会出错，因为 MMU 还未开启，因此只能用 adr 指令获取相对于 PC 值的一个相对地址，因为现在的 PC 值是 0x4008xxxx 。

## 遗留问题

### 使能 MMU 前的函数调用及全局变量使用

使能 MMU 前调用 `mx_svma_init()` 函数的函数，内部调用了很多函数以及使用了很多全局变量，如果代码体积较大过大（超过其相对跳转能力）则无法正常运行，因此需要指定这段代码为 PI（位置无关码），AC6 是有这样的能力的，暂时不知道 GCC 是否有这样的能力。