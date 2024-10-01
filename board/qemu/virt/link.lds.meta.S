#include "mxsetup.h"
#include "symbol.h"

ENTRY(__start)

/* the start address of code (.text* placement), occupies 512KB size */
#define CODE_ADDR 0x40080000
#define CODE_SIZE 0x80000
/* the start address of variable (.data* .bss* placement), occupies 512KB size */
#define VAR_ADDR CODE_ADDR + CODE_SIZE
#define VAR_SIZE 0x80000
/* the start address of kernel STACK, occupies 512KB size */
#define STACK_SIZE 0x80000
#define STACK_ADDR VAR_ADDR + VAR_SIZE + STACK_SIZE
/* the start address of kernel HEAP, occupies 1MB size */
#define HEAP_ADDR STACK_ADDR
#define HEAP_SIZE 0x100000

#if defined(MX_USE_MMU)
#undef CODE_ADDR
#define CODE_ADDR 0xffff000000080000
#endif

/**
 * FIXME: following information can append to the `.bss` section, but after `.bss` section, the value of counter `.`
 *        can't be the end of RAM_RW(0xffff000000100000 + 512K).
 *        i don't know how to force `.` to the end of RAM_RW(0xffff000000100000 + 512K).
 */

/* the stack base address, it is the top of stack (descending) */
_stack_base = STACK_ADDR;

/* the heap information */
_heap_start = HEAP_ADDR;    /* FIXME: how to align 4k if `_stack_base` is not 4k aligned */
_heap_end = HEAP_ADDR + HEAP_SIZE;

MEMORY
{
    RAM_CODE(rx)    : ORIGIN = CODE_ADDR, LENGTH = CODE_SIZE    /* qemu-virt code startup address is 0x40080000 */
    RAM_RW(rw)      : ORIGIN = VAR_ADDR, LENGTH = VAR_SIZE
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

    /* mxboardinit symbol array */
    symbol_section_build(mxboardinit, RAM_CODE)

    /* mxappinit symbol array */
    symbol_section_build(mxappinit, RAM_CODE)

    /* terminal symbol array */
    symbol_section_build(terminal, RAM_CODE)

    .data :
    {
        . = ALIGN(8);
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