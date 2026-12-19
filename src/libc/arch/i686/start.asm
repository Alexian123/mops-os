[BITS 32]

extern main

section .asm

global _start
_start:
    call main
    ret