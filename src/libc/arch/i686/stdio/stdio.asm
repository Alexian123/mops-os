[BITS 32]

section .asm

; void _putchar(int c)
global _putchar
_putchar:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    push eax
    mov eax, 4  ; cmd code 4 - putc
    int 80h
    add esp, 4

    pop ebp
    ret

; int _getchar(void)
global _getchar
_getchar:
    mov eax, 3  ; cmd code 3 - getc
    int 80h
    cmp eax, 0
    je _getchar
    ret