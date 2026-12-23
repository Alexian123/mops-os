#ifndef __PAGING_H__
#define __PAGING_H__

#include <arch/i686/common.h>
#include <types.h>

#define PAGING_CACHE_DISABLED       0b00010000
#define PAGING_WRITE_THROUGH        0b00001000
#define PAGING_ACCESS_FROM_ALL      0b00000100
#define PAGING_IS_WRITEABLE         0b00000010
#define PAGING_IS_PRESENT           0b00000001

typedef struct paging_4gb_directory PAGING_4GB_DIR;

PAGING_4GB_DIR* paging_create_4gb_dir(u8 flags);
void paging_destroy_4gb_dir(PAGING_4GB_DIR *dir);

void paging_switch(PAGING_4GB_DIR *dir);

// must be called after loading a page dir
extern void ASMCALL paging_enable(void);

int paging_is_aligned(void *addr);
u32 paging_get(PAGING_4GB_DIR *dir, void *vaddr);

int paging_set(PAGING_4GB_DIR *dir, void *vaddr, u32 val); // val[31:12] = phys addr
int paging_map_page(PAGING_4GB_DIR *dir, void *vaddr, void *phys, u8 flags);
int paging_map_range(PAGING_4GB_DIR *dir, void *start_vaddr, void *start_phys, u32 total_pages, u8 flags);
int paging_map_to(PAGING_4GB_DIR *dir, void *vaddr, void *phys, void *phys_end, u8 flags);

void* paging_align_address(void *addr);
void* paging_align_address_to_lower_page(void *addr);
void* paging_get_physical_address(PAGING_4GB_DIR *dir, void *vaddr);

#endif