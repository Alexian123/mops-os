section .asm

; extern void ASMCALL kernel_disable_interrupts(void)
global kernel_disable_interrupts
kernel_disable_interrupts:
    cli
    ret

; extern void ASMCALL kernel_enable_interrupts(void)
global kernel_enable_interrupts
kernel_enable_interrupts:
    sti
    ret

; extern void ASMCALL kernel_hang(void)
global kernel_hang
kernel_hang:
    cli
.trap:
    hlt
    jmp .trap
    ret ; how did I get here?

; extern void ASMCALL set_kernel_segment_regs(void)
global set_kernel_segment_regs
set_kernel_segment_regs:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    ret