section .asm

; extern void ASMCALL task_return(struct registers *regs)
global task_return
task_return:
    mov eax, [esp + 4]

    ; Build the privilege-transition IRET frame.
    push DWORD [eax + 44] ; SS
    push DWORD [eax + 40] ; ESP
    push DWORD [eax + 36] ; EFLAGS
    push DWORD [eax + 32] ; CS
    push DWORD [eax + 28] ; EIP

    ; Load user data segments.
    mov dx, [eax + 44]
    mov ds, dx
    mov es, dx
    mov fs, dx
    mov gs, dx

    ; Restore general-purpose registers.
    mov edi, [eax]
    mov esi, [eax + 4]
    mov ebp, [eax + 8]
    mov ebx, [eax + 12]
    mov edx, [eax + 16]
    mov ecx, [eax + 20]
    mov eax, [eax + 24]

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