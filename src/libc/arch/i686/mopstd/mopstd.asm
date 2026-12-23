[BITS 32]

section .asm

; int _exec(const char *filename, int argc, char **argv)
global _exec
_exec:
    push ebp
    mov ebp, esp

    ; push args in reverse order! ask how I know
    push DWORD [ebp + 16]
    push DWORD [ebp + 12]
    push DWORD [ebp + 8]
    mov eax, 1  ; cmd code 1 - proc_exec
    int 80h
    add esp, 12 ; pop 3 dwords

    pop ebp
    ret