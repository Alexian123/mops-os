#include <arch/i686/tasks/tss.h>
#include <arch/i686/gdt.h>

#include <libk/string.h>

extern void ASMCALL tss_load(int tss_segment);

void tss_init(void) {
    struct tss *tss = gdt_get_tss(); 
    memset(tss, 0, sizeof(*tss));
    tss->esp0 = 0x600000;
    tss->ss0 = KERNEL_DATA_SELECTOR;
    tss_load(0x28);
}