#include "kprocess.h"
#include "elfloader.h"

/**
 * execute a kernel process application (elf)
 * @param elf: the elf binary
 * @return: whether the application was successfully executed
 */
mx_bool_t mx_kprocess_exec (mx_uint8_pt elf)
{
    mx_bool_t ret = mx_false;
    
    /* calculate the size of elf's allocable section */
    mx_usize_t size = mx_elfloader_memsize(elf);
    
    /* allocate memory for elf */
    // TODO

    kmain_t main = mx_elfloader(elf, (mx_void_pt)0x40180000);
    if (main != mx_null)
    {
        main();
        ret = mx_true;
    }
    
    return ret;
}
