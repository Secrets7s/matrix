_stack_base = 0x40090000 + 0x80000;

MEMORY
{
    RAM_CODE(rx)    : ORIGIN = 0x40080000, LENGTH = 0x10000 /* qemu-virt 代码加载地址为 0x40080000 */
    RAM_RW(rw)      : ORIGIN = 0x40090000, LENGTH = 512K
}

SECTIONS
{
    .text :
    {
        *(.text.entrypoint)
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
    } > RAM_CODE

    .data :
    {
        _data_start = .;
        *(.data)
        *(.data.*)
        _data_end = .;
    } > RAM_RW

    .bss :
    {
        . = ALIGN(8);
        _bss_start = .;
        *(.bss)
        *(.bss.*)
        . = ALIGN(8);
        _bss_end = .;
        _heap_start = .;
    } > RAM_RW
}