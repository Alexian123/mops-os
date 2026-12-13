[BITS 32]

section .asm

global _start
_start:
    push msg
    mov eax, 1  ; cmd code 1 - puts
    int 80h
    add esp, 4  ; restore stack

putc:
    call wait_for_key

    xor eax, eax
    mov al, BYTE [c_int]
    mov BYTE [c_str], al

    push c_str
    mov eax, 1
    int 80h
    pop eax
    jmp putc
    
    jmp $   ; hang

wait_for_key:
    mov eax, 2  ; cmd code 1 - getc
    int 80h
    cmp eax, 0
    je wait_for_key
    mov DWORD [c_int], eax
    ret

section .data
msg: db 'Lu Lu Lu I have some apples!', 0Dh, 0Ah, 0 
c_int: dd 0
c_str: db 0, 0