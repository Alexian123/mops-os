#ifndef __COMMON_H__
#define __COMMON_H__

/* ------------------------- Compiler Headers ------------------------ */
#include <stdint.h>
#include <stddef.h>
/* ------------------------------------------------------------------- */


/* ----------------------- Compiler Attributes ----------------------- */
#define ATTR_PACKED     __attribute__((packed))
#define ASMCALL         __attribute__((cdecl))
/* ------------------------------------------------------------------- */


/* ---------------------------- Constants ---------------------------- */
#define KERNEL_CODE_SELECTOR            0x08
#define KERNEL_DATA_SELECTOR            0x10

#define MAX_INTERRUPTS                  512

#define HEAP_BLOCK_SIZE                 4096

#define KERNEL_HEAP_SIZE_BYTES          104857600   // 100 MB
#define KERNEL_HEAP_ADDRESS             0x01000000
#define KERNEL_HEAP_TABLE_ADDRESS       0x00007E00

#define USER_CODE_SEGMENT               0x1B
#define USER_DATA_SEGMENT               0x23

#define PROGRAM_VIRTUAL_ADDRESS         0x400000
#define PROGRAM_VIRTUAL_STACK_START     0x3FF000
#define PROGRAM_VIRTUAL_STACK_SIZE      1024 * 16   // 16 KB
#define PROGRAM_VIRTUAL_STACK_END       PROGRAM_VIRTUAL_STACK_START - PROGRAM_VIRTUAL_STACK_SIZE

#define MAX_PROCESS_MEM_ALLOCS          2048
#define MAX_PROCESSES                   64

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

#define NUM_GDT_SEGMENTS                6 
/* ------------------------------------------------------------------- */


/* -------------------------- Type Aliases --------------------------- */
typedef int8_t      i8;
typedef int16_t     i16;
typedef int32_t     i32;
typedef int64_t     i64;

typedef uint8_t     u8;
typedef uint16_t    u16;
typedef uint32_t    u32;
typedef uint64_t    u64;

typedef size_t      szt;
/* ------------------------------------------------------------------- */


/* -------------------------- Error Macros --------------------------- */
#define ERR_PTR(err)            ((void*)(intptr_t)(err))
#define PTR_ERR(ptr)            ((int)(intptr_t)(ptr))
#define IS_ERR(ptr)             ((uintptr_t)(ptr) >= (uintptr_t)-4095)
#define IS_ERR_OR_NULL(ptr)     (((uintptr_t)(ptr) >= (uintptr_t)-4095) || (ptr) == 0)
/* ------------------------------------------------------------------- */


/* --------------------- Return Codes (0 - 4095) --------------------- */
typedef enum _return_code
{
    STATUS_OK                           = 0,
    STATUS_IO_ERROR                     = 1,
    STATUS_INVALID_ARG_ERROR            = 2,
    STATUS_NO_MEMORY_ERROR              = 3,
    STATUS_BAD_PATH_ERROR               = 4,
    STATUS_FS_NOT_PRESENT_ERROR         = 5,
    STATUS_UNSUPPORTED_ERROR            = 6,

    STATUS_UNKNOWN_ERROR                = 4095,
} return_code_t;
/* ------------------------------------------------------------------- */

#endif