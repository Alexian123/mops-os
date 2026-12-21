#ifndef __KERNEL_UTILS_H__
#define __KERNEL_UTILS_H__

#include <arch/i686/common.h>

extern void ASMCALL kernel_disable_interrupts(void);
extern void ASMCALL kernel_enable_interrupts(void);
extern void ASMCALL kernel_hang(void);

void kernel_panic(const char *fmt, ...);
void kernel_resume(void);

#endif