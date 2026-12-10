#ifndef __GDT_H__
#define __GDT_H__

struct tss;

void gdt_init(void);
struct tss* gdt_get_tss(void);

#endif