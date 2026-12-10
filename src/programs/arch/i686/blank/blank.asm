[BITS 32]

section .asm

global _start
_start:
    mov eax, 0  ; cmd code 0
    int 80h
    
    jmp $   ; hang