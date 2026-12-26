#ifndef __CONFIG_H__
#define __CONFIG_H__

/* ---------------------------- Constants ---------------------------- */
#define MAX_INTERRUPTS                  512
#define CPU_EXCEPTIONS                  32
#define IRQ_START_INDEX                 0x20
#define IRQ_END_INDEX                   0x20 + 16

#define HEAP_BLOCK_SIZE                 4096

#define KERNEL_HEAP_SIZE_BYTES          104857600   // 100 MB
#define KERNEL_HEAP_ADDRESS             0x01000000
#define KERNEL_HEAP_TABLE_ADDRESS       0x00007E00

#define PROGRAM_VIRTUAL_ADDRESS         0x400000
#define PROGRAM_VIRTUAL_STACK_START     0x3FF000
#define PROGRAM_VIRTUAL_STACK_SIZE      1024 * 16   // 16 KB
#define PROGRAM_VIRTUAL_STACK_END       PROGRAM_VIRTUAL_STACK_START - PROGRAM_VIRTUAL_STACK_SIZE

#define MAX_PROCESS_MEM_ALLOCS          2048
#define MAX_PROCESSES                   64
#define MAX_PROCESS_CHILDREN            8
#define MAX_PROCESS_ARG_LEN             128         // bytes

#define DISK_SECTOR_SIZE                512         // bytes

// Path format: drive_no:/foo/bar/baz...
#define PATH_MAX_LEN                    128         // bytes
#define PATH_MAX_TOKEN_LEN              16          // bytes
#define PATH_MAX_TOKENS                 (PATH_MAX_LEN / PATH_MAX_TOKEN_LEN)
#define PATH_ROOT_DELIMITER             ':'         // after drive number
#define PATH_TOKEN_DELIMITER            '/'

#define MAX_FILESYSTEM_NAME_LEN         16
#define MAX_FILESYSTEMS                 16
#define MAX_FILE_DESCRIPTORS            512
#define MAX_INT80H_COMMANDS             1024

#define MAX_KEYBOARD_DRV_NAME_LEN       16
#define KEYBOARD_BUFFER_SIZE            1024        // bytes
/* ------------------------------------------------------------------- */

#endif