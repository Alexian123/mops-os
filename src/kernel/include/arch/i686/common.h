#ifndef __COMMON_H__
#define __COMMON_H__

/* ----------------------- Compiler Attributes ----------------------- */
#define ATTR_PACKED     __attribute__((packed))
#define ASMCALL         __attribute__((cdecl))
/* ------------------------------------------------------------------- */


/* ---------------------------- Constants ---------------------------- */
#define KERNEL_CODE_SELECTOR                0x08
#define KERNEL_DATA_SELECTOR                0x10

#define USER_CODE_SEGMENT                   0x1B
#define USER_DATA_SEGMENT                   0x23

#define NUM_GDT_SEGMENTS                    6

#define PAGING_TOTAL_ENTRIES_PER_TABLE      1024
#define PAGING_PAGE_SIZE                    4096

#define VGA_ADDRESS                         0xB8000
/* ------------------------------------------------------------------- */


#endif