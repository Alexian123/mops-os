#include <process/loader/elf_loader.h>

#include <arch/i686/paging.h>

#include <process/loader/formats/elf.h>
#include <fs/file.h>
#include <memory/kheap.h>
#include <status.h>
#include <config.h>
#include <types.h>

#include <libk/string.h>

struct elf_file
{
    char filename[PATH_MAX_TOKEN_LEN + 1];
    u32 in_mem_size;
    void *elf_memory;       // phys addr where file is loaded
    void *base_vaddr;       // lowest virtual addr of binary
    void *end_vaddr;        // end virtual addr of binary
    void *base_phys;        // phys base addr of binary
    void *end_phys;         // end phys addr of binary
    int crt_phdr_index;     // index for pheader iterator
};

static const char ELF_SIGNATURE[] = { 0x7F, 'E', 'L', 'F' };

static inline int _elf_loader_signature_is_valid(void *buf) {
    return memcmp(buf, (void*)ELF_SIGNATURE, sizeof(ELF_SIGNATURE)) == 0;
}

static inline int _elf_loader_class_is_valid(struct elf_header *hdr) {
    // reject 64 bit binaries
    return hdr->e_ident[EI_CLASS] == ELFCLASSNONE || 
        hdr->e_ident[EI_CLASS] == ELFCLASS32;
}

static inline int _elf_loader_encoding_is_valid(struct elf_header *hdr) {
    return hdr->e_ident[EI_DATA] == ELFDATANONE ||
        hdr->e_ident[EI_DATA] == ELFDATA2LSB;   // litte endian
}

static inline int _elf_loader_is_executable(struct elf_header *hdr) {
    return hdr->e_type == ET_EXEC && hdr->e_entry >= PROGRAM_VIRTUAL_ADDRESS;
}

static inline int _elf_loader_has_ph(struct elf_header *hdr) {
    return hdr->e_phoff != 0;
}

static inline struct elf_header* _elf_loader_get_header(struct elf_file *file) {
    return (struct elf_header*)file->elf_memory;
}

static inline struct elf32_shdr* _elf_loader_get_section_header(struct elf_header *hdr) {
    return (struct elf32_shdr*)((int)hdr + hdr->e_shoff);
}

static inline struct elf32_shdr* _elf_loader_get_section_header_entry(struct elf_header *hdr, int index) {
    return &(_elf_loader_get_section_header(hdr)[index]);
}

static inline struct elf32_phdr* _elf_loader_get_program_header(struct elf_header *hdr) {
    return (struct elf32_phdr*)((int)hdr + hdr->e_phoff);
}

static inline struct elf32_phdr* _elf_loader_get_program_header_entry(struct elf_header *hdr, int index) {
    return &(_elf_loader_get_program_header(hdr)[index]);
}

static inline void* _elf_loader_get_program_header_entry_base_phys(struct elf_file *file, struct elf32_phdr *phdr) {
    return (void*)((elf32_addr)file->elf_memory + phdr->p_offset);
}

static inline const char* _elf_loader_get_string_table(struct elf_header *hdr) {
    return (const char*)hdr + _elf_loader_get_section_header_entry(hdr, (int)hdr->e_shstrndx)->sh_offset;
}

static inline int _elf_loader_validate_loaded(struct elf_header *hdr) {
    return (hdr != NULL && 
        _elf_loader_signature_is_valid(hdr) && 
        _elf_loader_class_is_valid(hdr) &&
        _elf_loader_encoding_is_valid(hdr) &&
        _elf_loader_has_ph(hdr) &&
        _elf_loader_is_executable(hdr)
    ) ? STATUS_OK : -STATUS_INVALID_FILE_FORMAT;
}

static int _elf_loader_process_pheader_pt_load(struct elf_file *file, struct elf32_phdr *phdr) {
    if (!file || !file->elf_memory || !phdr || phdr->p_type != PT_LOAD) 
        return -STATUS_INVALID_ARG_ERROR;

    if (file->base_vaddr >= (void*)phdr->p_vaddr || file->base_vaddr == NULL) {
        file->base_vaddr = (void*)phdr->p_vaddr;
        elf32_addr phys = (elf32_addr)file->elf_memory + phdr->p_offset;
        file->base_phys = (void*)phys;
    }

    elf32_addr end_vaddr = phdr->p_vaddr + phdr->p_filesz;
    if (file->end_vaddr <= (void*)end_vaddr || file->end_vaddr == NULL) {
        file->end_vaddr = (void*)end_vaddr;
        elf32_addr phys = (elf32_addr)file->elf_memory + phdr->p_offset + phdr->p_filesz;
        file->end_phys = (void*)phys;
    }

    return STATUS_OK;
}

static int _elf_loader_process_pheader(struct elf_file *file, struct elf32_phdr *phdr) {
    if (!file || !file->elf_memory || !phdr) 
        return -STATUS_INVALID_ARG_ERROR;
    int res = STATUS_OK;

    switch (phdr->p_type) {
        case PT_LOAD:
            res = _elf_loader_process_pheader_pt_load(file, phdr);
            break;

        default:
            res = -STATUS_UNSUPPORTED_ERROR;
            break;
    }

    return res;
}

static int _elf_loader_process_program_headers(struct elf_file *file) {
    if (!file || !file->elf_memory) return -STATUS_INVALID_ARG_ERROR;
    int res = STATUS_OK;

    struct elf_header *hdr = _elf_loader_get_header(file);
    for (int i = 0; i < hdr->e_phnum; ++i) {
        struct elf32_phdr *phdr = _elf_loader_get_program_header_entry(hdr, i);
        res = _elf_loader_process_pheader(file, phdr);
        if (res != STATUS_OK)
            break;
    }

    return res;
}

static int _elf_loader_process_file(struct elf_file *file) {
    if (!file || !file->elf_memory) return -STATUS_INVALID_ARG_ERROR;

    struct elf_header *hdr = _elf_loader_get_header(file);
    int res = _elf_loader_validate_loaded(hdr);
    if (res != STATUS_OK) return res;

    res = _elf_loader_process_program_headers(file);

    return res;
}

ELF_FILE* elf_load(const char *filename) {
    if (!filename) return ERR_PTR(-STATUS_INVALID_ARG_ERROR);

    PATH *p = path_parse(filename);
    if (!p) return ERR_PTR(-STATUS_BAD_PATH_ERROR);

    struct filestat stat;
    int res = fs_fstat(p, &stat);
    if (res != STATUS_OK) {
        goto out_label;
    }

    fd_t fd = fs_fopen(p, FILE_MODE_READ);
    if (fd <= 0) {
        res = -STATUS_IO_ERROR;
        goto out_label;
    }

    ELF_FILE *out = kzalloc(sizeof(struct elf_file));
    if (!out) {
        res = -STATUS_NO_MEMORY_ERROR;
        goto out_label;
    }

    PATH_TOKEN *pt = path_get_last_token(p);
    if (!pt) {
        res = -STATUS_BAD_PATH_ERROR;
        goto out_label;
    }
    path_copy_token_text(pt, out->filename);

    out->elf_memory = kzalloc(stat.size);
    if (!out->elf_memory) {
        res = -STATUS_NO_MEMORY_ERROR;
        goto out_label;
    }
    out->in_mem_size = stat.size;

    res = fs_fread(out->elf_memory, stat.size, 1, fd);
    if (res != 1) {
        res = -STATUS_IO_ERROR;
        goto out_label;
    }

    res = _elf_loader_process_file(out);
    
out_label:
    path_destroy(p);
    fs_fclose(fd);
    if (res != STATUS_OK) {
        elf_free(out);
        return ERR_PTR(res);
    }
    return out;
}

void elf_free(ELF_FILE *file) {
    if (file) {
        if (file->elf_memory) {
            kfree(file->elf_memory);
        }
        kfree(file);
    }
}

void* elf_get_base_vaddr(ELF_FILE *file) {
    if (!file) return (void*)PROGRAM_VIRTUAL_ADDRESS;
    return file->base_vaddr;
}

void* elf_get_base_phys(ELF_FILE *file) {
    if (!file) return NULL;
    return file->base_phys;
}

void* elf_get_end_phys(ELF_FILE *file) {
    if (!file) return NULL;
    return file->end_phys;
}

void* elf_get_program_entry(ELF_FILE *file) {
    if (!file) return NULL;
    struct elf_header *hdr = _elf_loader_get_header(file);
    return (void*)hdr->e_entry;
}

int elf_iter_phdr_begin(ELF_FILE *file) {
    if (!file) return -STATUS_INVALID_ARG_ERROR;
    file->crt_phdr_index = 0;
    return STATUS_OK;
}

int elf_iter_phdr_next(ELF_FILE *file, struct elf_pheader_info *out) {   // 0 = ok, <0 end or error
    if (!file || file->crt_phdr_index < 0) 
        return -STATUS_INVALID_ARG_ERROR;

    struct elf_header *hdr = _elf_loader_get_header(file);
    if (file->crt_phdr_index >= hdr->e_phnum) 
        return -STATUS_BUFFER_EMPTY;   // reached end
    
    struct elf32_phdr *phdr = _elf_loader_get_program_header_entry(hdr, file->crt_phdr_index);
    if (out) {
        memset(out, 0, sizeof(*out));
        out->base_vaddr = (void*)phdr->p_vaddr;
        out->base_phys = _elf_loader_get_program_header_entry_base_phys(file, phdr);
        out->end_phys = (void*)((elf32_addr)out->base_phys + phdr->p_memsz);
        if (phdr->p_flags & PF_W) {
            out->is_writeable = 1;
        }
    }

    file->crt_phdr_index++;
    return STATUS_OK;
}