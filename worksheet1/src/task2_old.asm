%include "asm_io.inc"
extern print_int
extern print_nl
extern print_string
extern read_int
extern read_string

segment .data
    prompt_name     db "Enter your name: ", 0
    prompt_count    db "Enter count (51..99): ", 0
    err_small       db "Error: too small (< 51)", 0
    err_large       db "Error: too large (> 99)", 0
    welcome_prefix  db "Welcome, ", 0

segment .bss
    name    resb 64
    count   resd 1
    i       resd 1

segment .text
    global asm_main

; ============================================
; Task 2 — Input name & count, validate 51..99,
; then print "Welcome, <name>" count times.
; ============================================

asm_main:
    ; ask name
    mov     eax, prompt_name
    call    print_string
    call    print_nl

    mov     eax, name
    call    read_string

    ; ask count
    mov     eax, prompt_count
    call    print_string
    call    print_nl

    call    read_int
    mov     [count], eax

    ; validate: 51 <= count <= 99
    cmp     eax, 51
    jl      too_small
    cmp     eax, 100
    jge     too_large

    ; i = 0
    mov     dword [i], 0

loop_start:
    mov     eax, [i]
    cmp     eax, [count]
    jge     done

    ; print "Welcome, " + name
    mov     eax, welcome_prefix
    call    print_string
    mov     eax, name
    call    print_string
    call    print_nl

    inc     dword [i]
    jmp     loop_start

done:
    mov     eax, 0
    ret

too_small:
    mov     eax, err_small
    call    print_string
    call    print_nl
    mov     eax, 0
    ret

too_large:
    mov     eax, err_large
    call    print_string
    call    print_nl
    mov     eax, 0
    ret

section .note.GNU-stack noalloc noexec nowrite
