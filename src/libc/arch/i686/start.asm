[BITS 32]

extern main

section .asm

global _start
_start:
    push argv_ptr
    mov eax, 2  ; cmd code 2 - proc get args
    int 80h
    add esp, 4

    push DWORD [argv_ptr]   ; triple pointer type shi
    push eax                ; argc as ret from int 80h
    call main
    add esp, 8
    ret

section .data

argv_ptr:   dw 0