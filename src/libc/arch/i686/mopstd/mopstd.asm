[BITS 32]

section .asm

; int _exec(const char *filename)
global _exec
_exec:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    push eax
    mov eax, 1  ; cmd code 1 - proc_exec
    int 80h
    add esp, 4

    pop ebp
    ret