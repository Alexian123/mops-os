#ifndef __ELF_LOADER_H__
#define __ELF_LOADER_H__

#include <config.h>
#include <types.h>

struct elf_file
{
    char filename[PATH_MAX_TOKEN_LEN + 1];
    u32 in_mem_size;
    void *elf_memory;   // phys addr where file is loaded
    void *base_vaddr;   // lowest virtual addr of binary
    void *end_vaddr;    // end virtual addr of binary
    void *base_phys;    // phys base addr of binary
    void *end_phys;     // end phys addr of binary
};

#endif