#include "elfloader.h"
#include "compiler.h"

mx_section(".kapp.label") const static mx_elfloader_label_t label = {
    .magic = MX_ELFLOADER_LABEL_MAGIC
};
