#include <arch/i686/gdt.h>
#include <arch/i686/common.h>
#include <arch/i686/tasks/tss.h>
#include <arch/i686/kernel_utils.h>

#include <libk/string.h>

struct gdt
{
    u16 segment;
    u16 base_lo;
    u8 base_bits_16_to_23;
    u8 access;
    u8 flags_hi_lo;
    u8 base_bits_24_to_31;
} ATTR_PACKED;

struct gdt_sane
{
    u32 base;
    u32 limit;
    u8 type;
};

static struct tss tss;

static struct gdt gdt_entries[NUM_GDT_SEGMENTS];

struct gdt_sane gdt_sane_entries[NUM_GDT_SEGMENTS] = {
    { .base = 0x00,         .limit = 0x00,          .type = 0x00 },     // null descriptor
    { .base = 0x00,         .limit = 0xFFFFFFFF,    .type = 0x9A },     // kernel code descriptor
    { .base = 0x00,         .limit = 0xFFFFFFFF,    .type = 0x92 },     // kernel data descriptor
    { .base = 0x00,         .limit = 0xFFFFFFFF,    .type = 0xF8 },     // user code descriptor
    { .base = 0x00,         .limit = 0xFFFFFFFF,    .type = 0xF2 },     // user data descriptor
    { .base = (u32)&tss,    .limit = sizeof(tss),   .type = 0xE9 }      // tss descriptor
};

extern void ASMCALL gdt_load(struct gdt *gdt, int size);

static void _gdt_encode_entry(struct gdt_sane src, u8 *dst) {
    if ((src.limit > UINT16_MAX + 1) && ((src.limit & 0xFFF) != 0xFFF)) {
        kernel_panic("Bad gdt entry! Lock in and do better!");
    }

    dst[6] = 0x40;
    if (src.limit > UINT16_MAX + 1) {
        src.limit >>= 12;
        dst[6] = 0xC0;
    }

    // encode the limit
    dst[0] = src.limit & 0xFF;
    dst[1] = (src.limit >> 8) & 0xFF;
    dst[6] |= (src.limit >> 16) & 0x0F;

    // encode the base
    dst[2] = src.base & 0xFF;
    dst[3] = (src.base >> 8) & 0xFF;
    dst[4] = (src.base >> 16) & 0xFF;
    dst[7] = (src.base >> 24) & 0xFF;

    // encode the type
    dst[5] = src.type;
}

static void _gdt_convert_sane_to_expected(struct gdt_sane *sane, struct gdt *out, int total_entries) {
    for (int i = 0; i < total_entries; ++i) {
        _gdt_encode_entry(sane[i], (u8*)&out[i]);
    }
}

void gdt_init(void) {
    memset(gdt_entries, 0, sizeof(gdt_entries));
    _gdt_convert_sane_to_expected(gdt_sane_entries, gdt_entries, NUM_GDT_SEGMENTS);
    gdt_load(gdt_entries, sizeof(gdt_entries) - 1);
}

struct tss* gdt_get_tss(void) {
    return &tss;
}