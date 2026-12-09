#ifndef __PAGING_H__
#define __PAGING_H__

#include <common.h>

#define PAGING_CACHE_DISABLED       0b00010000
#define PAGING_WRITE_THROUGH        0b00001000
#define PAGING_ACCESS_FROM_ALL      0b00000100
#define PAGING_IS_WRITEABLE         0b00000010
#define PAGING_IS_PRESENT           0b00000001

#define PAGING_TOTAL_ENTRIES_PER_TABLE      1024
#define PAGING_PAGE_SIZE                    4096

typedef struct paging_4gb_directory PAGING_4GB_DIR;

PAGING_4GB_DIR* paging_create_4gb_dir(u8 flags);
void paging_destroy_4gb_dir(PAGING_4GB_DIR *dir);

void paging_switch(PAGING_4GB_DIR *dir);

// must be called after loading a page dir
extern void ASMCALL paging_enable(void);

int paging_is_aligned(void *addr);

int paging_map_to(PAGING_4GB_DIR *dir, void *vaddr, void *phys, void *phys_end, u8 flags);

void* paging_align_address(void *addr);

#endif