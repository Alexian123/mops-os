#ifndef __TSS_H__
#define __TSS_H__

#include <arch/i686/common.h>
#include <types.h>

struct tss
{
    u32 link;
    u32 esp0;       // kernel esp
    u32 ss0;        // kernel ss
    u32 esp1;
    u32 esp2;
    u32 ss2;
    u32 sr3;
    u32 eip;
    u32 eflags;
    u32 eax; u32 ecs; u32 edx; u32 ebx;
    u32 esp; u32 ebp;
    u32 esi; u32 edi;
    u32 es; u32 cs; u32 ss; u32 ds; u32 fs; u32 gs;
    u32 ldtr; u32 iopb;
} ATTR_PACKED;

void tss_init(void);

#endif