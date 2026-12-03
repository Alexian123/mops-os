#include <drivers/disk.h>
#include <port_io.h>
#include <libk/string.h>

#define DISK_TYPE_PHYS  0

#define ATA_PRIMARY_IO       0x1F0
#define ATA_PRIMARY_CTRL     0x3F6

#define ATA_REG_DATA         0x00
#define ATA_REG_ERROR        0x01
#define ATA_REG_SECCOUNT     0x02
#define ATA_REG_LBA0         0x03
#define ATA_REG_LBA1         0x04
#define ATA_REG_LBA2         0x05
#define ATA_REG_HDDEVSEL     0x06
#define ATA_REG_STATUS       0x07
#define ATA_REG_COMMAND      0x07

#define ATA_CMD_READ         0x20
#define ATA_CMD_WRITE        0x30
#define ATA_CMD_FLUSH        0xE7

#define ATA_STATUS_BSY       0x80
#define ATA_STATUS_DF        0x20
#define ATA_STATUS_DRQ       0x08
#define ATA_STATUS_ERR       0x01

#define ATA_TIMEOUT          1000000

typedef unsigned int disk_type_t;

struct disk
{
    disk_type_t type;
    u32 sector_size;
    u32 total_sectors;
    int id;
    struct filesystem *fs;
    fs_context_t fs_context;
};

static struct disk saved_disk;

static int _ata_wait_not_busy(void) {
    for (u32 i = 0; i < ATA_TIMEOUT; i++) {
        u8 status = inb(ATA_PRIMARY_IO + ATA_REG_STATUS);

        if (status == 0x00 || status == 0xFF)
            return -STATUS_IO_ERROR;

        if (!(status & ATA_STATUS_BSY)) {
            if (status & (ATA_STATUS_ERR | ATA_STATUS_DF))
                return -STATUS_IO_ERROR;

            return 0;
        }
    }

    return -STATUS_IO_ERROR;
}

static int _ata_wait_drq(void) {
    for (u32 i = 0; i < ATA_TIMEOUT; i++) {
        u8 status = inb(ATA_PRIMARY_IO + ATA_REG_STATUS);

        if (status == 0x00 || status == 0xFF)
            return -STATUS_IO_ERROR;

        if (!(status & ATA_STATUS_BSY)) {
            if (status & (ATA_STATUS_ERR | ATA_STATUS_DF))
                return -STATUS_IO_ERROR;

            if (status & ATA_STATUS_DRQ)
                return 0;
        }
    }

    return -STATUS_IO_ERROR;
}

static void _ata_400ns_delay(void) {
    for (int i = 0; i < 4; i++)
        inb(ATA_PRIMARY_CTRL);
}

static int _ata_prepare_command(u32 lba, int total, u8 command) {
    if (total < 1 || total > 255)
        return -STATUS_INVALID_ARG_ERROR;

    if (lba > 0x0FFFFFFF || (u32)(total - 1) > 0x0FFFFFFF - lba)
        return -STATUS_INVALID_ARG_ERROR;

    // Select primary master and LBA mode.
    outb(ATA_PRIMARY_IO + ATA_REG_HDDEVSEL, 0xE0 | ((lba >> 24) & 0x0F));

    _ata_400ns_delay();

    int res = _ata_wait_not_busy();
    if (res != 0)
        return res;

    outb(ATA_PRIMARY_IO + ATA_REG_SECCOUNT, (u8)total);
    outb(ATA_PRIMARY_IO + ATA_REG_LBA0, (u8)lba);
    outb(ATA_PRIMARY_IO + ATA_REG_LBA1, (u8)(lba >> 8));
    outb(ATA_PRIMARY_IO + ATA_REG_LBA2, (u8)(lba >> 16));

    outb(ATA_PRIMARY_IO + ATA_REG_COMMAND, command);

    _ata_400ns_delay();

    return 0;
}

#include <drivers/vga_text.h>

// ATA
// read from Primary Disk
static int _disk_read_sectors(u32 lba, int total, void *dst) {
    if (!dst || total < 1)
        return -STATUS_INVALID_ARG_ERROR;

    int res = _ata_prepare_command(lba, total, ATA_CMD_READ);
    if (res != 0)
        return res;

    u16 *dstw = (u16*)dst;

    for (int i = 0; i < total; i++) {
        res = _ata_wait_drq();
        if (res != 0)
            return res;

        for (int j = 0; j < 256; j++)
            *dstw++ = inw(ATA_PRIMARY_IO + ATA_REG_DATA);
    }

    res = _ata_wait_not_busy();
    if (res != 0)
        return res;

    return total;
}

// ATA
// write to Primary Disk
int _disk_write_sectors(u32 lba, int total, const void *src) {
    if (!src || total < 1)
        return -STATUS_INVALID_ARG_ERROR;

    int res = _ata_prepare_command(lba, total, ATA_CMD_WRITE);
    if (res != 0)
        return res;

    const u16 *srcw = (const u16*)src;

    for (int i = 0; i < total; i++) {
        res = _ata_wait_drq();
        if (res != 0)
            return res;

        for (int j = 0; j < 256; j++)
            outw(ATA_PRIMARY_IO + ATA_REG_DATA, *srcw++);
    }

    // Wait for the final sector to finish writing.
    res = _ata_wait_not_busy();
    if (res != 0)
        return res;

    // Flush the drive's write cache.
    outb(ATA_PRIMARY_IO + ATA_REG_COMMAND, ATA_CMD_FLUSH);

    _ata_400ns_delay();

    return _ata_wait_not_busy() == 0 ? total : -STATUS_IO_ERROR;
}

void disk_mount(int id) {
    if (id != 0) return; // only support primary disk for now
    memset(&saved_disk, 0, sizeof(struct disk));
    saved_disk.type = DISK_TYPE_PHYS;
    saved_disk.sector_size = DISK_SECTOR_SIZE;
    saved_disk.total_sectors = DISK_TOTAL_SECTORS;
    saved_disk.fs = fs_mount(&saved_disk);
    saved_disk.id = id;
}

void disk_unmount(int id) {
    if (id != 0) return; // only support primary disk for now
    fs_unmount(&saved_disk);
}

DISK* disk_get(int id) {
    if (id != 0) return NULL;
    return &saved_disk;
}

int disk_read_blocks(DISK *disk, u32 lba, int total, void *dst) {
    if (disk != &saved_disk) return -STATUS_IO_ERROR;
    return _disk_read_sectors(lba, total, dst);
}

int disk_write_blocks(DISK *disk, u32 lba, int total, const void *src) {
    if (disk != &saved_disk) return -STATUS_IO_ERROR;
    return _disk_write_sectors(lba, total, src);
}

int disk_get_id(DISK *disk) {
    if (!disk) return -STATUS_INVALID_ARG_ERROR;
    return disk->id;
}

int disk_get_sector_size(DISK *disk) {
    if (!disk) return -STATUS_INVALID_ARG_ERROR;
    return disk->sector_size;
}

int disk_get_total_sectors(DISK *disk) {
    if (!disk) return -STATUS_INVALID_ARG_ERROR;
    return disk->total_sectors;
}

fs_context_t disk_get_fs_context(DISK *disk) {
    if (!disk) return NULL;
    return disk->fs_context;
}

void disk_set_fs_context(DISK *disk, fs_context_t fs_context) {
    if (disk) {
        disk->fs_context = fs_context;
    }
}

struct filesystem* disk_get_fs(DISK *disk) {
    if (!disk) return NULL;
    return disk->fs;
}