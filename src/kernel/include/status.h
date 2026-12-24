#ifndef __STATUS_H__
#define __STATUS_H__

#include <types.h>

/* -------------------------- Error Macros --------------------------- */
#define ERR_PTR(err)            ((void*)(iptr)(err))
#define PTR_ERR(ptr)            ((int)(iptr)(ptr))
#define IS_ERR(ptr)             ((uptr)(ptr) >= (uptr)-4095)
#define IS_ERR_OR_NULL(ptr)     (((uptr)(ptr) >= (uptr)-4095) || (ptr) == 0)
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
    STATUS_BUFFER_EMPTY                 = 7,
    STATUS_INVALID_FILE_FORMAT          = 8,
    STATUS_FORBIDDEN                    = 9,

    STATUS_UNKNOWN_ERROR                = 4095
} return_code_t;
/* ------------------------------------------------------------------- */


#endif