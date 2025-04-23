# 时间线记录

本文档主要记录开发调试时遇到的所有问题。

## 2025.04.28

**问题现象**

在 STM32F4 移植过程中，为了让 STACK 不占用 FLASH 的空间，需要将 STACK 指定为 ZI (.bss) ：

```shell
# 链接脚本
RW_IRAM2 +0 {	/* STACK, load address == execution address */
	.ANY (STACK, +First)
}
# 代码 vector.S
	AREA    STACK, NOINIT, READWRITE, ALIGN=3
    SPACE   MXSETUP_BOOT_STACK_SIZE
__stack_base
# readelf -S matrix.elf，见 [6] 的 NOBITS 属性
Section Headers:
  [Nr] Name              Type            Addr     Off    Size   ES Flg Lk Inf Al
  [ 0]                   NULL            00000000 000000 000000 00      0   0  0
  [ 1] ER_IROM1          PROGBITS        08000000 000038 008484 00  AX  0   0  4
  [ 2] mxboardinit       PROGBITS        08008484 0084bc 000018 00  WA  0   0  4
  [ 3] terminal          PROGBITS        0800849c 0084d4 000024 00  WA  0   0  4
  [ 4] RW_IRAM1          PROGBITS        20000000 0084f8 0001e8 00  WA  0   0  4
  [ 5] RW_IRAM1          NOBITS          200001e8 0086e0 007700 00  WA  0   0  4
  [ 6] RW_IRAM2          NOBITS          200078e8 0086e0 000800 00  WA  0   0  8
```

给 STACK 区域加 NOINIT 属性让其变成 ZI (.bss) ，但是加了之后运行会出错，理论上加不加 NOINIT 属性只会影响 STACK 是否存储在 FLASH 上，不会影响程序的行为。

使用 OPENOCD 跟踪程序发现全局变量 activetd 变量的值为 0xffffffff ，这导致线程在第一次调度时（mxboot 中）走了错误的分支（理论上第一次调度时 activetd = mx_null），因此开始怀疑是否是清理 .bss 段的代码是否出现问题。

经过追踪时候发现清理 .bss 代码没有问题，于是使用 GDB 的 `watch activetd` 指令监控在哪里修改了 activetd = 0xffffffff ，发现在复制 .data 节的代码修改了 activetd ：

```c
// arch\arm\cortex-m4\common.c
void copy_data_section ()
{
    for (mx_usize_t i = 0; &__data_start_flash[i] < __data_end_flash; i++)
    {
        ((mx_uint32_pt)__data_start)[i] = ((mx_uint32_pt)__data_start_flash)[i];
    }
}
```

行 4 中有个低级的错误是 `&__data_start_flash[i]` ，它按 1 字节递进的，因此要改成按 4 字节递进可以了。

> 总结：细心细心细心！！！
