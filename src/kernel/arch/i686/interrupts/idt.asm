section .asm

%define MAX_INTERRUPTS 512

extern general_interrupt_handler
extern int80h_handler

%macro interrupt_service_routine 1
    isr%1:
        cli
        pushad
        push esp            ; interrupt frame pointer
        push DWORD %1       ; push interrupt number
        call general_interrupt_handler
        add esp, 8
        popad
        sti
        iret
%endmacro

%assign i 0
%rep MAX_INTERRUPTS
    interrupt_service_routine i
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
    add esp, 8

    ; preserve the int80h_handler result while restoring registers
    mov [esp + 28], eax

    popad
    sti
    iret

section .data

%macro isr_ptr_table_entry 1
    dd isr%1
%endmacro

global isr_ptr_table
isr_ptr_table:
    %assign i 0
    %rep MAX_INTERRUPTS
        isr_ptr_table_entry i
    %assign i i+1
    %endrep