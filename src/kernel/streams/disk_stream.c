#include <streams/disk_stream.h>

#include <arch/i686/drivers/disk.h>

#include <memory/kheap.h>
#include <status.h>

#include <libk/string.h>

struct disk_stream
{
    DISK *disk;
    u32 sector;
    u32 offset;
    char buf[DISK_SECTOR_SIZE];
};

DISK_STREAM* disk_stream_create(int disk_id) {
    DISK *disk = disk_get(disk_id);
    if (!disk)  return NULL;

    struct disk_stream *stream = kzalloc(sizeof(struct disk_stream));
    if (!stream) return NULL;

    stream->disk = disk;
    return stream;
}

void disk_stream_destroy(DISK_STREAM *stream) {
    if (stream) kfree(stream);
}

int disk_stream_seek(DISK_STREAM *stream, u32 sector, u32 offset) {
    if (!stream || !stream->disk) return -STATUS_INVALID_ARG_ERROR;
    u32 sector_size = (u32)disk_get_sector_size(stream->disk);
    if (offset >= sector_size) return -STATUS_INVALID_ARG_ERROR;
    stream->sector = sector;
    stream->offset = offset;
    return STATUS_OK;
}

int disk_stream_get_pos(DISK_STREAM *stream, u32 *sector_out, u32 *offset_out) {
    if (!stream || !stream->disk || !sector_out || !offset_out) return -STATUS_INVALID_ARG_ERROR;
    *sector_out = stream->sector;
    *offset_out = stream->offset;
    return STATUS_OK;
}

void disk_stream_advance(DISK_STREAM *stream, u32 count) {
    u32 sector_size = (u32)disk_get_sector_size(stream->disk);
    stream->offset += count;
    stream->sector += stream->offset / sector_size;
    stream->offset %= sector_size;
}

int disk_stream_read_bytes(DISK_STREAM *stream, int count, void *dst) {
    if (!stream || !stream->disk || count < 0 || !dst)
        return -STATUS_INVALID_ARG_ERROR;

    if (count == 0)
        return 0;
    
    u32 sector_size = (u32)disk_get_sector_size(stream->disk);
    u32 total_sectors = (u32)disk_get_total_sectors(stream->disk);
    char *cdst = (char *)dst;
    int bytes_read = 0;

    while (bytes_read < count) {
        if (stream->sector >= total_sectors) {
            break;
        }

        int available = (int)sector_size - (int)stream->offset;
        int remaining = count - bytes_read;
        int to_read = remaining < available ? remaining : available;

        int res = disk_read_blocks(stream->disk, stream->sector, 1, stream->buf);
        if (res != 1) {
            break;
        }

        memcpy(cdst, stream->buf + stream->offset, (size_t)to_read);

        cdst += to_read;
        bytes_read += to_read;

        disk_stream_advance(stream, (u32)to_read);
    }

    return bytes_read;
}

int disk_stream_write_bytes(DISK_STREAM *stream, int count, const void *src) {
    if (!stream || !stream->disk || count < 0 || !src)
        return -STATUS_INVALID_ARG_ERROR;

    if (count == 0)
        return 0;

    u32 sector_size = (u32)disk_get_sector_size(stream->disk);
    u32 total_sectors = (u32)disk_get_total_sectors(stream->disk);
    const char *csrc = (const char *)src;
    int bytes_written = 0;

    while (bytes_written < count) {
        if (stream->sector >= total_sectors)
            break;

        int available = (int)sector_size - (int)stream->offset;
        int remaining = count - bytes_written;
        int to_write = remaining < available ? remaining : available;

        // Preserve the rest of the sector for partial-sector writes.
        if (stream->offset != 0 || to_write != (int)sector_size) {
            if (disk_read_blocks(stream->disk, stream->sector, 1, stream->buf) != 1)
                break;
        }

        memcpy(stream->buf + stream->offset, csrc, (size_t)to_write);

        if (disk_write_blocks(stream->disk, stream->sector, 1, stream->buf) != 1)
            break;

        csrc += to_write;
        bytes_written += to_write;

        disk_stream_advance(stream, (uint32_t)to_write);
    }

    return bytes_written;
}

int disk_stream_read_sectors(DISK_STREAM *stream, int count, void *dst) {
    if (!stream || !stream->disk || !dst || count < 0)
        return -1;

    u32 sector_size = (u32)disk_get_sector_size(stream->disk);
    u32 total_sectors = (u32)disk_get_total_sectors(stream->disk);

    if (sector_size == 0) return -1;

    if ((u64)stream->sector + count > total_sectors)
        return -1;

    char *cdst = (char *)dst;
    for (int i = 0; i < count; ++i) {
        int res = disk_stream_read_bytes(stream, (int)sector_size, cdst);
        if (res != (int)sector_size)
            return i;
        cdst += sector_size;
    }

    return count;
}

int disk_stream_write_sectors(DISK_STREAM *stream, int count, const void *src) {
    if (!stream || !stream->disk || !src || count < 0)
        return -1;

    u32 sector_size = (u32)disk_get_sector_size(stream->disk);
    u32 total_sectors = (u32)disk_get_total_sectors(stream->disk)   ;

    if (sector_size == 0) return -1;

    if ((u64)stream->sector + count > total_sectors)
        return -1;

    const char *csrc = (const char *)src;
    for (int i = 0; i < count; ++i) {
        int res = disk_stream_write_bytes(stream, (int)sector_size, csrc);
        if (res != (int)sector_size)
            return i;
        csrc += sector_size;
    }

    return count;
}

