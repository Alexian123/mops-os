#ifndef __FILE_H__
#define __FILE_H__

#include <fs/path.h>
#include <types.h>
#include <config.h>

#define FILE_STAT_RDONLY    0x01

typedef enum file_seek_mode
{
    SEEK_SET,
    SEEK_CUR,
    SEEK_END
} file_seek_mode_t;

typedef enum file_mode
{
    FILE_MODE_READ,
    FILE_MODE_WRITE,
    FILE_MODE_READWRITE,
    FILE_MODE_APPEND
} file_mode_t;


typedef enum file_type
{
    FILE_TYPE_REGULAR,
    FILE_TYPE_DIRECTORY
} file_type_t;

typedef int fd_t;

struct filestat
{
    char name[PATH_MAX_TOKEN_LEN];
    file_type_t type;
    u64 size;
    u32 creation_time;
    u32 last_access_time;
    u16 flags;
};

typedef void* fd_private_t; // private context handle for file descriptor

typedef void* fs_context_t; // private context handle for filesystem

typedef struct disk DISK; // from drivers/disk.h

// fs context management
typedef fs_context_t (*fs_mount_func_t)(DISK *disk);
typedef void (*fs_unmount_func_t)(fs_context_t fs_context);

// fs operations
typedef int (*fs_touch_func_t)(fs_context_t fs_context, PATH *path);
typedef int (*fs_delete_func_t)(fs_context_t fs_context, PATH *path);
typedef int (*fs_truncate_func_t)(fs_context_t fs_context, PATH *path, u64 size);
typedef int (*fs_mkdir_func_t)(fs_context_t fs_context, PATH *path);
typedef int (*fs_rmdir_func_t)(fs_context_t fs_context, PATH *path);
typedef int (*fs_copy_func_t)(fs_context_t fs_context, PATH *src, PATH *dst, int overwrite);
typedef int (*fs_move_func_t)(fs_context_t fs_context, PATH *src, PATH *dst, int overwrite);

// directory iteration
typedef int (*fs_lsdir_begin_func_t)(fs_context_t fs_context, PATH *path);
typedef int (*fs_lsdir_next_func_t)(fs_context_t fs_context, struct filestat *stat_out);

// file operations
typedef fd_private_t (*fs_fopen_func_t)(fs_context_t fs_context, PATH *path, file_mode_t mode);
typedef int (*fs_fclose_func_t)(fs_context_t fs_context, fd_private_t private);
typedef int (*fs_fstat_func_t)(fs_context_t fs_context, PATH *path, struct filestat *stat_out);
typedef int (*fs_fseek_func_t)(fs_context_t fs_context, fd_private_t private, int offset, file_seek_mode_t whence);
typedef szt (*fs_fread_func_t)(fs_context_t fs_context, void *dst, szt size, szt nmemb, fd_private_t private);
typedef szt (*fs_fwrite_func_t)(fs_context_t fs_context, const void *src, szt size, szt nmemb, fd_private_t private);

// fs interface
struct filesystem
{
    fs_mount_func_t mount;    // should return not NULL if disk is using this fs
    fs_unmount_func_t unmount;
    fs_touch_func_t touch;
    fs_delete_func_t delete;
    fs_truncate_func_t truncate;
    fs_mkdir_func_t mkdir;
    fs_rmdir_func_t rmdir;
    fs_copy_func_t copy;
    fs_move_func_t move;
    fs_lsdir_begin_func_t lsdir_begin;
    fs_lsdir_next_func_t lsdir_next;
    fs_fopen_func_t fopen;
    fs_fclose_func_t fclose;
    fs_fstat_func_t fstat;
    fs_fseek_func_t fseek;
    fs_fread_func_t fread;
    fs_fwrite_func_t fwrite;
    char name[MAX_FILESYSTEM_NAME_LEN];
};

void fs_init(void);
void fs_add(struct filesystem *fs);

struct filesystem* fs_mount(DISK *disk);
void fs_unmount(DISK *disk);

int fs_touch(PATH *path);
int fs_delete(PATH *path);
int fs_truncate(PATH *path, u64 size);
int fs_mkdir(PATH *path);
int fs_rmdir(PATH *path);
int fs_copy(PATH *src, PATH *dst, int overwrite);
int fs_move(PATH *src, PATH *dst, int overwrite);

int fs_lsdir_begin(PATH *path);
int fs_lsdir_next(PATH *path, struct filestat *stat_out);

fd_t fs_fopen(PATH *path, file_mode_t mode);
int fs_fclose(fd_t fd);
int fs_fstat(PATH *path, struct filestat *stat_out);
int fs_fseek(fd_t fd, int offset, file_seek_mode_t whence);
szt fs_fread(void *dst, szt size, szt nmemb, fd_t fd);
szt fs_fwrite(const void *src, szt size, szt nmemb, fd_t fd);

#endif