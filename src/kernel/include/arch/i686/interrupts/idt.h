#ifndef __IDT_H__
#define __IDT_H__

#include <arch/i686/common.h>
#include <types.h>

typedef void (*interrupt_callback_func_t)(void);

struct interrupt_frame
{
    u32 edi;
    u32 esi;
    u32 ebp;
    u32 reserved;
    u32 ebx;
    u32 edx;
    u32 ecx;
    u32 eax;
    u32 ip;
    u32 cs;
    u32 flags;
    u32 esp;
    u32 ss;
} ATTR_PACKED;

void idt_init(void);
void idt_set_callback(int interrupt, interrupt_callback_func_t callback);

#endif