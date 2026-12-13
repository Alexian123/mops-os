section .asm

%define MAX_INTERRUPTS 512

extern interrupt_handler
extern int80h_handler

%macro interrupt 1
    int%1:
        cli
        pushad
        push esp            ; interrupt frame pointer
        push DWORD %1       ; push interrupt number
        call interrupt_handler
        add esp, 8
        popad
        sti
        iret
%endmacro

%assign i 0
%rep MAX_INTERRUPTS
    interrupt i
%assign i i+1
%endrep

; void ASMCALL idt_load(struct idt_desc *idt_descriptor)
global idt_load
idt_load:
    push ebp
    mov ebp, esp

    mov ebx, [ebp + 8]  ; first arg
    lidt [ebx]

    pop ebp
    ret

; extern void ASMCALL int80h_wrapper(void)
global int80h_wrapper
int80h_wrapper:
    cli
    pushad

    push esp                    ; pointer to interrupt frame
    push eax                    ; command code
    call int80h_handler
    mov DWORD [tmp_res], eax    ; save return value
    add esp, 8

    popad
    mov eax, [tmp_res]
    sti
    iret

section .data

%macro interrupt_ptr_table_entry 1
    dd int%1
%endmacro

global interrupt_ptr_table
interrupt_ptr_table:
    %assign i 0
    %rep MAX_INTERRUPTS
        interrupt_ptr_table_entry i
    %assign i i+1
    %endrep

tmp_res: dd 0