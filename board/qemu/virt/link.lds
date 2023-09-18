ENTRY(__start)
/**
 * FIXME: following information can append to the `.bss` section, but after `.bss` section, the value of counter `.`
 *        can't be the end of RAM_RW(0xffff000000100000 + 512K).
 *        i don't know how to force `.` to the end of RAM_RW(0xffff000000100000 + 512K).
 */

/* the stack base address, it is the top of stack (descending) */
_stack_base = 0xffff000000100000 + 512K + 512K;

/* the heap information */
_heap_start = _stack_base;  /* FIXME: how to align 4k if `_stack_base` is not 4k aligned */
_heap_end = _heap_start + 1M;

MEMORY
{
    RAM_CODE(rx)    : ORIGIN = 0xffff000000080000, LENGTH = 0x80000 /* qemu-virt code startup address is 0x40080000 */
    RAM_RW(rw)      : ORIGIN = 0xffff000000100000, LENGTH = 512K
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
    } > RAM_RW
}