#include <fs/file.h>

#include <arch/i686/drivers/disk.h>
#include <arch/i686/kernel_utils.h>

#include <fs/pugfs/pugfs.h>
#include <memory/kheap.h>
#include <status.h>

#include <libk/string.h>

struct file_descriptor
{
    int index;
    struct filesystem *fs;
    fs_context_t fs_context; // private data for internal fs
    fd_private_t private; // private data for internal fd
};

struct filesystem *fs_arr[MAX_FILESYSTEMS];
struct file_descriptor *fd_arr[MAX_FILE_DESCRIPTORS];

static void _fs_builtin_load() {
    fs_add(pugfs_init());
}

static struct filesystem** _get_free_fs() {
    for (int i = 0; i < MAX_FILESYSTEMS; ++i) {
        if (fs_arr[i] == NULL) {
            return &fs_arr[i];
        }
    }
    return NULL;
}

static int _create_file_descriptor(struct file_descriptor **out_desc) {
    int res = -STATUS_NO_MEMORY_ERROR;
    for (int i = 0; i < MAX_FILE_DESCRIPTORS; ++i) {
        if (fd_arr[i] == NULL) {
            struct file_descriptor *desc = kzalloc(sizeof(struct file_descriptor));
            if (!desc) break;

            // fd's start at 1 
            desc->index = i + 1;
            fd_arr[i] = desc;
            *out_desc = desc;
            res = 0;
            break;
        }
    }
    return res;
}

static void _destroy_file_descriptor(struct file_descriptor *desc) {
    fd_arr[desc->index - 1] = 0;
    kfree(desc);
}

static struct file_descriptor* _get_file_descriptor(int index) {
    if (index <= 0 || index > MAX_FILE_DESCRIPTORS) return NULL;
    return fd_arr[index - 1];
}

void fs_init(void) {
    memset(fd_arr, 0, sizeof(fd_arr));
    memset(fs_arr, 0, sizeof(fs_arr));
    _fs_builtin_load();
}

void fs_add(struct filesystem *fs) {
    if (!fs) return;
    struct filesystem **free_fs = _get_free_fs();
    if (!free_fs) {
        kernel_panic("No free filesystem slots left");
    }
    *free_fs = fs;
}

struct filesystem* fs_mount(DISK *disk) {
    if (!disk) return NULL;
    for (int i = 0; i < MAX_FILESYSTEMS; ++i) {
        if (fs_arr[i] != NULL) {
            fs_context_t fs_context = fs_arr[i]->mount(disk);
            if (fs_context) {
                disk_set_fs_context(disk, fs_context);
                return fs_arr[i];
            }
        }
    }
    return NULL;
}

void fs_unmount(DISK *disk) {
    if (!disk) return;
    struct filesystem *fs = disk_get_fs(disk);
    if (fs) {
        fs->unmount(disk);
        disk_set_fs_context(disk, NULL);
    }
}

int fs_touch(PATH *path) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->touch(fs_context, path);
}

int fs_delete(PATH *path) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->delete(fs_context, path);
}

int fs_truncate(PATH *path, u64 size) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->truncate(fs_context, path, size);
}

int fs_mkdir(PATH *path) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->mkdir(fs_context, path);
}

int fs_rmdir(PATH *path) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->rmdir(fs_context, path);
}

int fs_copy(PATH *src, PATH *dst, int overwrite) {
    if (!src || !dst) return -STATUS_INVALID_ARG_ERROR;

    int src_drive_no = path_get_drive_number(src);
    DISK *src_disk = disk_get(src_drive_no);
    if (!src_disk) return -STATUS_IO_ERROR;
    struct filesystem *src_fs = disk_get_fs(src_disk);
    if (!src_fs) return -STATUS_IO_ERROR;
    fs_context_t src_fs_context = disk_get_fs_context(src_disk);
    if (!src_fs_context) return -STATUS_IO_ERROR;

    int dst_drive_no = path_get_drive_number(dst);
    DISK *dst_disk = disk_get(dst_drive_no);
    if (!dst_disk) return -STATUS_IO_ERROR;
    struct filesystem *dst_fs = disk_get_fs(dst_disk);
    if (!dst_fs) return -STATUS_IO_ERROR;
    fs_context_t dst_fs_context = disk_get_fs_context(dst_disk);
    if (!dst_fs_context) return -STATUS_IO_ERROR;

    // For now, only support copying within the same filesystem within the same disk
    if ((src_fs != dst_fs) || (src_fs_context != dst_fs_context)) 
        return -STATUS_UNSUPPORTED_ERROR;

    return src_fs->copy(src_fs_context, src, dst, overwrite);
}

int fs_move(PATH *src, PATH *dst, int overwrite) {
    if (!src || !dst) return -STATUS_INVALID_ARG_ERROR;

    int src_drive_no = path_get_drive_number(src);
    DISK *src_disk = disk_get(src_drive_no);
    if (!src_disk) return -STATUS_IO_ERROR;
    struct filesystem *src_fs = disk_get_fs(src_disk);
    if (!src_fs) return -STATUS_IO_ERROR;
    fs_context_t src_fs_context = disk_get_fs_context(src_disk);
    if (!src_fs_context) return -STATUS_IO_ERROR;

    int dst_drive_no = path_get_drive_number(dst);
    DISK *dst_disk = disk_get(dst_drive_no);
    if (!dst_disk) return -STATUS_IO_ERROR;
    struct filesystem *dst_fs = disk_get_fs(dst_disk);
    if (!dst_fs) return -STATUS_IO_ERROR;
    fs_context_t dst_fs_context = disk_get_fs_context(dst_disk);
    if (!dst_fs_context) return -STATUS_IO_ERROR;

    // For now, only support moving within the same filesystem within the same disk
    if ((src_fs != dst_fs) || (src_fs_context != dst_fs_context)) 
        return -STATUS_UNSUPPORTED_ERROR;

    return src_fs->move(src_fs_context, src, dst, overwrite);
}

int fs_lsdir_begin(PATH *path) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->lsdir_begin(fs_context, path);
}

int fs_lsdir_next(PATH *path, struct filestat *stat_out) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->lsdir_next(fs_context, stat_out);
}

fd_t fs_fopen(PATH *path, file_mode_t mode) {
    if (!path) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    fd_private_t fd_private_data = fs->fopen(fs_context, path, mode);
    if (fd_private_data == NULL) {
        return -STATUS_IO_ERROR;
    }

    struct file_descriptor *fd = NULL;
    int res = _create_file_descriptor(&fd);
    if (res < 0) {
        return -STATUS_INVALID_ARG_ERROR;
    }

    fd->fs = fs;
    fd->private = fd_private_data;
    fd->fs_context = fs_context;

    return fd->index;
}

int fs_fclose(fd_t fd) {
    if (fd < 1) return -STATUS_INVALID_ARG_ERROR;

    struct file_descriptor *desc = _get_file_descriptor(fd);
    if (!desc) return -STATUS_INVALID_ARG_ERROR;

    int res = desc->fs->fclose(desc->fs_context, desc->private);

    if (res == STATUS_OK) {
        _destroy_file_descriptor(desc);
    }

    return res;
}

int fs_fstat(PATH *path, struct filestat *stat_out) {
    if (!path || !stat_out) return -STATUS_INVALID_ARG_ERROR;

    int drive_no = path_get_drive_number(path);
    DISK *disk = disk_get(drive_no);
    if (!disk) return -STATUS_IO_ERROR;
    struct filesystem *fs = disk_get_fs(disk);
    if (!fs) return -STATUS_IO_ERROR;
    fs_context_t fs_context = disk_get_fs_context(disk);
    if (!fs_context) return -STATUS_IO_ERROR;

    return fs->fstat(fs_context, path, stat_out);
}

int fs_fseek(fd_t fd, int offset, file_seek_mode_t whence) {
    if (fd < 1) return -STATUS_INVALID_ARG_ERROR;

    struct file_descriptor *desc = _get_file_descriptor(fd);
    if (!desc) return -STATUS_INVALID_ARG_ERROR;

    return desc->fs->fseek(desc->fs_context, desc->private, offset, whence);
}

szt fs_fread(void *dst, szt size, szt nmemb, fd_t fd) {
    if (!dst || fd < 1) return -STATUS_INVALID_ARG_ERROR;

    struct file_descriptor *desc = _get_file_descriptor(fd);
    if (!desc) return -STATUS_INVALID_ARG_ERROR;

    return desc->fs->fread(desc->fs_context, dst, size, nmemb, desc->private);
}

szt fs_fwrite(const void *src, szt size, szt nmemb, fd_t fd) {
    if (!src || fd < 1) return -STATUS_INVALID_ARG_ERROR;

    struct file_descriptor *desc = _get_file_descriptor(fd);
    if (!desc) return -STATUS_INVALID_ARG_ERROR;

    return desc->fs->fwrite(desc->fs_context, src, size, nmemb, desc->private);
}