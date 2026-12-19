[BITS 32]

section .asm

global kbd_echo
kbd_echo:
    push msg
    mov eax, 1  ; cmd code 1 - puts
    int 80h
    add esp, 4  ; restore stack
.loop:
    call wait_for_key
    push eax
    mov eax, 3  ; cmd code 3 - putc
    int 80h
    add esp, 4
    jmp .loop

wait_for_key:
    mov eax, 2  ; cmd code 2 - getc
    int 80h
    cmp eax, 0
    je wait_for_key
    ret

section .data
msg: db 'Lu Lu Lu I have some apples!', 0Dh, 0Ah, 0 