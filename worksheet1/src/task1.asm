%include "asm_io.inc"

segment .data
    num1 dd 10
    num2 dd 20

segment .text
    global asm_main

asm_main:
    mov eax, [num1]
    add eax, [num2]
    call print_int
    call print_nl
    ret
;section .note.GNU-stack noalloc noexec nowrite
