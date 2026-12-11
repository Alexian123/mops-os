[BITS 32]

section .asm

global _start
_start:
    push 6
    push 61
    mov eax, 0  ; cmd code 0
    int 80h
    add esp, 8  ; restore stack
    
    jmp $   ; hang