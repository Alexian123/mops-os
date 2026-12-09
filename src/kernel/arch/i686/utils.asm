section .asm

; extern void ASMCALL disable_interrupts(void)
global disable_interrupts
disable_interrupts:
    cli
    ret

; extern void ASMCALL enable_interrupts(void)
global enable_interrupts
enable_interrupts:
    sti
    ret

; extern void ASMCALL hang(void)
global hang
hang:
    cli
.trap
    hlt
    jmp .trap
    ret ; how did I get here?

; extern void ASMCALL set_kernel_segment_regs(void)
global set_kernel_segment_regs
set_kernel_segment_regs:
    mov ax, 0xA
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    ret