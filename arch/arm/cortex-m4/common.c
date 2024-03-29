#include "stdtype.h"

void clean_bss_section ()
{
    extern void Image$$RW_IRAM1$$ZI$$Base;
    extern void Image$$RW_IRAM1$$ZI$$Limit;
    for (mx_uint8_pt next = (mx_uint8_pt)&Image$$RW_IRAM1$$ZI$$Base; next < (mx_uint8_pt)&Image$$RW_IRAM1$$ZI$$Limit; next++)
    {
        *next = 0;
    }
}

void copy_data_section ()
{
    extern void Image$$RW_IRAM1$$RW$$Base;
    extern void Load$$RW_IRAM1$$RW$$Base;
    extern void Load$$RW_IRAM1$$RW$$Limit;
    mx_addr_t ram_start = (mx_addr_t)&Image$$RW_IRAM1$$RW$$Base;
    mx_addr_t rom_start = (mx_addr_t)&Load$$RW_IRAM1$$RW$$Base;
    mx_addr_t rom_end = (mx_addr_t)&Load$$RW_IRAM1$$RW$$Limit;
    mx_size_t rw_size = (rom_end - rom_start) / 4;
    for (mx_size_t i = 0; i < rw_size; i++)
    {
        ((mx_uint32_pt)ram_start)[i] = ((mx_uint32_pt)rom_start)[i];
    }
    /**
     * ISSUE:
     * ---- readelf -S matrix.axf
     * [Nr] Name              Type            Addr     Off    Size   ES Flg Lk Inf Al
     * [ 3] RW_IRAM1          PROGBITS        20000000 004560 000068 00  WA  0   0  8
     * [ 4] RW_IRAM1          NOBITS          20001050 0045c8 007030 00  WA  0   0  4
     * 备注：addr 是链接地址，off 是节在 elf 文件中的偏移，由于 elf 装载在 0x08000000 处，因此 RW 在磁盘上的起始地址为 0x08004560
     * 
     * 这里能看出 RW_IRAM1 的 RW 大小为 0x68，节 4 的起始 `链接地址` 为 0x20001050，这就不知道为什么了，中间存在一块间隙 (0x20001050 - 0x20000068)，
     * 问题在于 `&Image$$RW_IRAM1$$RW$$Limit` 的值不是 0x20000068 而是 20001050，这就是上面的代码使用 `&Load$$RW_IRAM1$$RW$$Limit` 来计算 RW 大小的原因。
     */
}
