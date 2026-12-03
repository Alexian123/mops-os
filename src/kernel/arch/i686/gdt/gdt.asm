section .asm

; extern void ASMCALL gdt_load(struct gdt *gdt, int size)
global gdt_load
gdt_load:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    mov [gdt_desc + 2], eax

    mov ax, [ebp + 12]
    mov [gdt_desc], ax

    lgdt [gdt_desc]

    pop ebp
    ret

section .data

gdt_desc:
    dw 0x00     ; limit
    dd 0x00     ; base