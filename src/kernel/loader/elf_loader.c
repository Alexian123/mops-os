#include <loader/elf_loader.h>

#include <arch/i686/paging.h>
#include <arch/i686/kernel_utils.h>

#include <loader/formats/elf.h>
#include <fs/file.h>
#include <memory/kheap.h>
#include <status.h>

#include <libk/string.h>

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

static struct elf_header* _elf_loader_get_header(struct elf_file *file) {
    if (!file) return NULL;
    return (struct elf_header*)file->elf_memory;
}

static struct elf32_shdr* _elf_loader_get_section_header(struct elf_header *hdr) {
    if (!hdr) return NULL;
    return (struct elf32_shdr*)((int)hdr + hdr->e_shoff);
}

static struct elf32_shdr* _elf_loader_get_section_header_entry(struct elf_header *hdr, int index) {
    if (!hdr || index < 0) return NULL;
    return &(_elf_loader_get_section_header(hdr)[index]);
}

static struct elf32_phdr* _elf_loader_get_program_header(struct elf_header *hdr) {
    if (!hdr) return NULL;
    if (hdr->e_phoff == 0) return NULL; // missing pheader
    return (struct elf32_phdr*)((int)hdr + hdr->e_phoff);
}

static struct elf32_phdr* _elf_loader_get_program_header_entry(struct elf_header *hdr, int index) {
    if (!hdr || index < 0) return NULL;
    return &(_elf_loader_get_program_header(hdr)[index]);
}

static const char* _elf_loader_get_string_table(struct elf_header *hdr) {
    if (!hdr) return NULL;
    struct elf32_shdr *entry = _elf_loader_get_section_header_entry(hdr, (int)hdr->e_shstrndx);
    if (!entry) return NULL;
    return (const char*)hdr + entry->sh_offset;
}

static int _elf_loader_validate_loaded(struct elf_header *hdr) {
    return (hdr != NULL && 
        _elf_loader_signature_is_valid(hdr) && 
        _elf_loader_class_is_valid(hdr) &&
        _elf_loader_encoding_is_valid(hdr) &&
        _elf_loader_has_ph(hdr)) ? STATUS_OK : -STATUS_INVALID_ARG_ERROR;
}