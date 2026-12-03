#ifndef __PUGFS_H__
#define __PUGFS_H__

#include <fs/file.h>

#define PUGFS_FILENAME_BYTES 32     // must be padded with '\0'

typedef struct pugfs PUGFS;

enum pugfs_error_codes
{
    PUGFS_ERR_OK = 0,
    PUGFS_ERR_INVALID_ARG = -1,
    PUGFS_ERR_NOT_FOUND = -2,
    PUGFS_ERR_NOT_A_FILE = -3,
    PUGFS_ERR_NOT_A_DIR = -4,
    PUGFS_ERR_DIR_NOT_EMPTY = -5,
    PUGFS_ERR_TYPE_MISMATCH = -6,
    PUGFS_ERR_DST_IS_CHILD_OF_SRC = -7,
    PUGFS_ERR_INVALID_FTABLE = -8,
    PUGFS_ERR_NO_MEMORY = -9,
    PUGFS_ERR_WRITE_FAIL = -10,
    PUGFS_ERR_READ_FAIL = -11,
    PUGFS_ERR_STREAM_SEEK_FAIL = -12,
    PUGFS_ERR_NEED_OVERWRITE = -13,
    PUGFS_ERR_ITER_FAIL = -14,
    PUGFS_ERR_UNKNOWN = -100
};

struct filesystem* pugfs_init(void);

#endif