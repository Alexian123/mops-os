section .asm

; extern void ASMCALL task_restore_gp_regs(struct registers *regs)
global task_restore_gp_regs
task_restore_gp_regs:
    push ebp
    mov ebp, esp

    mov ebx, [ebp + 8]
    mov edi, [ebx]
    mov esi, [ebx + 4]
    mov ebp, [ebx + 8]
    mov edx, [ebx + 16]
    mov ecx, [ebx + 20]
    mov eax, [ebx + 24]
    mov ebx, [ebx + 12]

    pop ebp
    ret

; extern void ASMCALL task_return(struct registers *regs)
global task_return
task_return:
    mov ebp, esp
    
    mov ebx, [ebp + 4]      ; regs struct base
    push DWORD [ebx + 44]   ; push ds/ss
    push DWORD [ebx + 40]   ; push esp
    
    ; push the flags
    pushf
    pop eax
    or eax, 0x200
    push eax

    push DWORD [ebx + 32]   ; push cs
    push DWORD [ebx + 28]   ; push ip

    ; setup segment registers
    mov ax, [ebx + 44]
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    ; restore general purpose regs
    push DWORD [ebp + 4]
    call task_restore_gp_regs
    add esp, 4  ; restore the stack

    ; Screw you guys, I'm going to User Land!
    iretd

; extern void ASMCALL task_set_user_segment_regs(void)
global task_set_user_segment_regs
task_set_user_segment_regs:
    mov ax, 0x23
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    ret