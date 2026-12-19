#ifndef __ELF_LOADER_H__
#define __ELF_LOADER_H__

typedef struct elf_file ELF_FILE;

struct elf_pheader_info
{
    void *base_vaddr;
    void *base_phys;
    void *end_phys;
    int is_writeable; 
};

ELF_FILE* elf_load(const char *filename);
void elf_free(ELF_FILE *file);

void* elf_get_base_vaddr(ELF_FILE *file);
void* elf_get_base_phys(ELF_FILE *file);
void* elf_get_end_phys(ELF_FILE *file);
void* elf_get_program_entry(ELF_FILE *file);

int elf_iter_phdr_begin(ELF_FILE *file);
int elf_iter_phdr_next(ELF_FILE *file, struct elf_pheader_info *out);   // 0 = ok, <0 end or error

#endif