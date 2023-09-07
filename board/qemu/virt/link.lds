ENTRY(__start)
_stack_base = 0xffff000040100000 + 512K + 512K;

MEMORY
{
    RAM_CODE(rx)    : ORIGIN = 0xffff000040080000, LENGTH = 0x80000 /* qemu-virt 代码加载地址为 0x40080000 */
    RAM_RW(rw)      : ORIGIN = 0xffff000040100000, LENGTH = 512K
}

SECTIONS
{
    .text :
    {
        KEEP(*(.text.entrypoint));
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
    } > RAM_CODE

    .mxboardinit :
    {
        . = ALIGN(8);
        mxboardinit_start = .;
        KEEP(*(SORT_BY_NAME(.mxboardinit_*)));
        mxboardinit_end = .;
    } > RAM_CODE

    .mxappinit :
    {
        . = ALIGN(8);
        mxappinit_start = .;
        KEEP(*(SORT_BY_NAME(.mxappinit_*)));
        mxappinit_end = .;
    } > RAM_CODE

    .terminal :
    {
        . = ALIGN(8);
        terminal_start = .;
        KEEP(*(SORT_BY_NAME(.terminal_*)));
        terminal_end = .;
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