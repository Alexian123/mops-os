[BITS 32]

section .asm

; int _exec(const char *filename, int argc, char **argv, int run_in_background)
global _exec
_exec:
    push ebp
    mov ebp, esp

    ; push args in reverse order! ask how I know
    push DWORD [ebp + 20]
    push DWORD [ebp + 16]
    push DWORD [ebp + 12]
    push DWORD [ebp + 8]
    mov eax, 1  ; cmd code 1 - proc_exec
    int 80h
    add esp, 16 ; pop 3 dwords

    pop ebp
    ret

; int _get_child_state(void)
global _get_child_state
_get_child_state:
    push ebp
    mov ebp, esp

    mov eax, 7              ; cmd code 7 - proc_get_child_state
    int 80h

    pop ebp
    ret
    
; int _get_child_exit_code(void)
global _get_child_exit_code
_get_child_exit_code:
    push ebp
    mov ebp, esp

    mov eax, 8              ; cmd code 8 - proc_get_child_exit_code
    int 80h

    pop ebp
    ret

; void _exit(int status)
global _exit
_exit:
    push ebp
    mov ebp, esp

    push DWORD [ebp + 8]
    mov eax, 0  ; cmd code 0 - proc_exit
    int 80h
    ; should not reach this
    add esp, 4

    pop ebp
    ret

; int _proc_list(unsigned int *pid_out, int max)
global _proc_list
_proc_list:
    push ebp
    mov ebp, esp

    push DWORD [ebp + 12]
    push DWORD [ebp + 8]
    mov eax, 9  ; cmd code 9 - proc_list
    int 80h
    add esp, 8

    pop ebp
    ret

; int _proc_get_name(unsigned int pid, char *name_out, int max_len)
global _proc_get_name
_proc_get_name:
    push ebp
    mov ebp, esp

    push DWORD [ebp + 16]
    push DWORD [ebp + 12]
    push DWORD [ebp + 8]
    mov eax, 10  ; cmd code 10 - proc_get_name
    int 80h
    add esp, 12

    pop ebp
    ret

; int _proc_signal(unsigned int pid, int signal)
global _proc_signal
_proc_signal:
    push ebp
    mov ebp, esp

    push DWORD [ebp + 12]
    push DWORD [ebp + 8]
    mov eax, 11  ; cmd code 11 - proc_signal
    int 80h
    add esp, 8

    pop ebp
    ret

; unsigned int _proc_get_pid(void)
global _proc_get_pid
_proc_get_pid:
    push ebp
    mov ebp, esp

    mov eax, 12  ; cmd code 12 - _proc_get_pid
    int 80h

    pop ebp
    ret

; int _proc_bring_to_front(unsigned int pid)
global _proc_bring_to_front
_proc_bring_to_front:
    push ebp
    mov ebp, esp

    push DWORD [ebp + 8]
    mov eax, 13  ; cmd code 13 - proc_bring_to_front
    int 80h
    add esp, 4

    pop ebp
    ret