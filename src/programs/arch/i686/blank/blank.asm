[BITS 32]

section .asm

global _start
_start:
    push msg
    mov eax, 1  ; cmd code 1 - puts
    int 80h
    add esp, 4  ; restore stack
    
    jmp $   ; hang

section .data
msg: db 'Lu Lu Lu I have some apples!', 0Dh, 0Ah, 0 