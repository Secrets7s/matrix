               PRESERVE8      ; fix the L6306W waring
               AREA |.text|, CODE, READONLY
/* the system entry point */
__start         PROC
               EXPORT  __start [WEAK]
               IMPORT mxboot
               IMPORT clean_bss_section
               IMPORT copy_data_section
               /* clear the .bss section */
               ldr r0, =clean_bss_section
               blx r0
               /* copy the .data's data from FLASH to RAM, need use `--datacompressor off` option
                  in armlink that turn off auto COMPRESSED function */
               ldr r0, =copy_data_section
               blx r0
               /* boot system */
               ldr r0, =mxboot
               blx r0
               b .
               nop            ; fix the A1581W waring
               ENDP

               END
