[BITS 32]

section .asm

; void* _malloc(size_t size)
global _malloc
_malloc:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    push eax
    mov eax, 5  ; cmd code 5 - malloc
    int 80h
    add esp, 4

    pop ebp
    ret

; void _free(void *ptr)
global _free
_free:
    push ebp
    mov ebp, esp

    mov eax, [ebp + 8]
    push eax
    mov eax, 6  ; cmd code 6 - free
    int 80h
    add esp, 4

    pop ebp
    ret