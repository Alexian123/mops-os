#ifndef __DISK_STREAM_H__
#define __DISK_STREAM_H__

#include <common.h>

typedef struct disk_stream DISK_STREAM;

DISK_STREAM* disk_stream_create(int disk_id);
void disk_stream_destroy(DISK_STREAM *stream);

int disk_stream_seek(DISK_STREAM *stream, u32 sector, u32 offset);
int disk_stream_get_pos(DISK_STREAM *stream, u32 *sector_out, u32 *offset_out);

// Advances the stream by count bytes, potentially moving to the next sector
void disk_stream_advance(DISK_STREAM *stream, u32 count);

int disk_stream_read_bytes(DISK_STREAM *stream, int count, void *dst);
int disk_stream_write_bytes(DISK_STREAM *stream, int count, const void *src);

int disk_stream_read_sectors(DISK_STREAM *stream, int count, void *dst);
int disk_stream_write_sectors(DISK_STREAM *stream, int count, const void *src);


#endif 