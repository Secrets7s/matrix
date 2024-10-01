#include "elfloader.h"
#include "elf64.h"
#include "bit.h"

/**
 * calcute the memory size of elf that it need
 * @param elf: the elf binary
 * @return: memory size
 */
mx_usize_t mx_elfloader_memsize (mx_uint8_pt elf)
{
    mx_usize_t ret = 0;
    
    mx_elf64_obj_shdr_foreach(elf, shdr, {
        if (GETMSK(shdr->sh_flags, ELF64_SHDR_SH_FLAGS_ALLOC_MASK))
        {
            ret += shdr->sh_size;
        }
    });

    return ret;
}

/**
 * load elf to the specified address
 * @param elf: the elf binary
 * @param addr: the address that the elf load to
 * @return: the entry point of the elf
 */
kmain_t mx_elfloader (mx_uint8_pt elf, mx_void_pt addr)
{
    mx_elf64_analysis_t analysis;
    if (!mx_elf64_analysis_init(&analysis, elf))
    {
        return mx_null;
    }
    /* elf check */
    mx_elf64_sym_pt sym_bss_start = mx_elf64_symbol_getbyname(&analysis, "_bss_start");
    mx_elf64_sym_pt sym_bss_end = mx_elf64_symbol_getbyname(&analysis, "_bss_end");
    if (sym_bss_start == mx_null || sym_bss_end == mx_null)
    {
        return mx_null;
    }
    /* load elf to memory */
    mx_elf64_shdr_foreach(&analysis, shdr, {
        if (GETMSK(shdr->sh_flags, ELF64_SHDR_SH_FLAGS_ALLOC_MASK) && shdr->sh_type != ELF64_SHDR_SH_TYPE_NOBITS)
        {
            if (shdr->sh_addr >= MX_ELFLOADER_STARTADDR)
            {
                mx_addr_t offset = shdr->sh_addr - MX_ELFLOADER_STARTADDR;
                mx_memcpy((mx_uint8_pt)((mx_addr_t)addr + offset), (mx_uint8_pt)mx_elf64_section_paddr(&analysis, shdr), shdr->sh_size);
            }
        }
    });
    /* relocation */
    mx_elf64_shdr_foreach(&analysis, shdr, {
        if (shdr->sh_type == ELF64_SHDR_SH_TYPE_RELA)
        {
            mx_elf64_rela_foreach(&analysis, shdr, rela, {
                /* get the virtual address of the symbol corresponding to the rela */
                mx_uint64_t symaddr = mx_elf64_rela_symvaddr(&analysis, shdr, rela);
                /* get the virtual address which need to repair */
                mx_uint64_t repaddr = mx_elf64_relx_repvaddr(&analysis, shdr, rela);
                /* calcuate the relocated address */
                mx_elf64_sym_pt sym = mx_elf64_relx_symbol(&analysis, shdr, rela);
                if (sym->st_shndx != ELF64_SYM_ST_SHNDX_ABS)    // the symbol of an absolute address belongs to the kernel symbol
                {
                    symaddr = symaddr - MX_ELFLOADER_STARTADDR + (mx_uint64_t)addr;
                }
                repaddr = repaddr - MX_ELFLOADER_STARTADDR + (mx_uint64_t)addr;

                if (!mx_elfloader_relx_repair(rela->r_info.type, repaddr, symaddr))
                {
                    return mx_null;
                }
            })
        }
        else if (shdr->sh_type == ELF64_SHDR_SH_TYPE_REL)
        { /* TODO: to be supplemented */ }
    });
    /* clean up .bss */
    mx_uint64_t bss_start = mx_elf64_symbol_vaddr(&analysis, sym_bss_start);
    mx_uint64_t bss_end = mx_elf64_symbol_vaddr(&analysis, sym_bss_end);
    mx_memset((mx_uint8_pt)bss_start, 0, bss_end - bss_start);

    return (kmain_t)(analysis.ehdr->e_entry - MX_ELFLOADER_STARTADDR + (mx_uint64_t)addr);
}
