[BITS 32]

extern main     ; int main(int argc, char **argv)
extern _exit    ; void _exit(int status)

section .asm

global _start
_start:
    ; get argc & argv
    mov DWORD [argv_ptr], 0
    push argv_ptr
    mov eax, 2  ; cmd code 2 - proc get args
    int 80h
    add esp, 4

    ; call main
    push DWORD [argv_ptr]   ; triple pointer type shi
    push eax                ; argc as ret val from int 80h
    call main
    add esp, 8

    ; call _exit
    push eax    ; return code of main
    call _exit
    add esp, 4
    
    ; hopefully not
    ret

section .data

argv_ptr:   dw 0    ; char ***argv_ptr