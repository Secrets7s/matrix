#ifndef __ELFLOADER_H
#define __ELFLOADER_H
#include "stdtype.h"
#include "mxsetup.h"

/* default start address of kapp memory map */
// #define MX_ELFLOADER_STARTADDR KPROCESS_APP_STARTADDR
#define MX_ELFLOADER_STARTADDR 0x40000

/**
 * function [ mx_elfloader_relx_repair ] implementation
 * @prototype: mx_bool_t mx_elfloader_relx_repair (mx_usize_t type, mx_addr_t repaddr, mx_addr_t symaddr);
 *      @param type: the relocation type
 *      @param repaddr: the code address which need to repair
 *      @param symaddr: the symbol address which use to repair
 *      @return: the result of repair operation
 * @desc: this function implement by arch/abi
 */
extern mx_bool_t mx_elfloader_relx_repair (mx_usize_t type, mx_addr_t repaddr, mx_addr_t symaddr);

/* the application entry point */
typedef void (*kmain_t) (void);

/* calcute the memory size of elf that it need */
mx_usize_t mx_elfloader_memsize (mx_uint8_pt elf);
/* load elf to the specified address */
kmain_t mx_elfloader (mx_uint8_pt elf, mx_void_pt addr);

#endif
