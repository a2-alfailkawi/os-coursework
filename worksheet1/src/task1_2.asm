%include "asm_io.inc"

segment .data
    a   dd  7
    b   dd  3
    c   dd  2

segment .text
    global asm_main

; ============================================
; Task 1.2 — Arithmetic Operations
; ============================================

asm_main:
    ; sum = a + b  -> 10
    mov     eax, [a]
    add     eax, [b]
    call    print_int
    call    print_nl

    ; diff = a - c -> 5
    mov     eax, [a]
    sub     eax, [c]
    call    print_int
    call    print_nl

    ; prod = b * c -> 6
    mov     eax, [b]
    imul    dword [c]
    call    print_int
    call    print_nl
