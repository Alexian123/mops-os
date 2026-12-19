[BITS 32]

section .asm

; void _puts(const char *s)
global _puts
_puts:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    push eax
    mov eax, 1  ; cmd code 1 - puts
    int 80h
    add esp, 4

    pop ebp
    ret

; void _putchar(int c)
global _putchar
_putchar:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    push eax
    mov eax, 3  ; cmd code 3 - putc
    int 80h
    add esp, 4

    pop ebp
    ret

; int _getchar(void)
global _getchar
_getchar:
    mov eax, 2  ; cmd code 2 - getc
    int 80h
    cmp eax, 0
    je _getchar
    ret