#ifndef __ELF_LOADER_H__
#define __ELF_LOADER_H__

typedef struct elf_file ELF_FILE;

ELF_FILE* elf_load(const char *filename);
void elf_free(ELF_FILE *file);

void* elf_get_base_vaddr(ELF_FILE *file);
void* elf_get_base_phys(ELF_FILE *file);
void* elf_get_end_phys(ELF_FILE *file);

#endif