#ifndef __DISK_H__
#define __DISK_H__

#include <common.h>
#include <fs/file.h>

typedef struct disk DISK;

void disk_mount(int id);
void disk_unmount(int id);

DISK* disk_get(int id);

int disk_read_blocks(DISK *disk, u32 lba, int total, void *dst);
int disk_write_blocks(DISK *disk, u32 lba, int total, const void *src);

int disk_get_id(DISK *disk);
int disk_get_sector_size(DISK *disk);
int disk_get_total_sectors(DISK *disk);

void disk_set_fs_context(DISK *disk, fs_context_t fs_context);
fs_context_t disk_get_fs_context(DISK *disk);

struct filesystem* disk_get_fs(DISK *disk);

#endif