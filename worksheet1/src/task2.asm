%include "asm_io.inc"

segment .data
    prompt_name     db "Enter your name: ", 0
    prompt_count    db "Enter count (51..99): ", 0
    err_small       db "Error: too small (< 51)", 0
    err_large       db "Error: too large (> 99)", 0
    welcome_prefix  db "Welcome, ", 0

segment .bss
    name    resb 64      ; buffer for the name
    count   resd 1       ; user count
    i       resd 1       ; loop counter

segment .text
    global asm_main

; --------------------------------
; asm_main
; --------------------------------
asm_main:
    ; ask for name
    mov     eax, prompt_name
    call    print_string
    call    print_nl

    mov     eax, name
    call    read_string       ; read name into buffer "name"

    ; ask for count
    mov     eax, prompt_count
    call    print_string
    call    print_nl

    call    read_int          ; result in EAX
    mov     [count], eax

    ; validate: 51..99
    cmp     eax, 51
    jl      too_small
    cmp     eax, 100
    jge     too_large

    ; i = 0
    mov     dword [i], 0

loop_start:
    mov     eax, [i]
    cmp     eax, [count]
    jge     done              ; if i >= count → finish

    ; print "Welcome, " + name
    mov     eax, welcome_prefix
    call    print_string

    mov     eax, name
    call    print_string
    call    print_nl

    inc     dword [i]
    jmp     loop_start

too_small:
    mov     eax, err_small
    call    print_string
    call    print_nl
    ret

too_large:
    mov     eax, err_large
    call    print_string
    call    print_nl
    ret

done:
    ret

section .note.GNU-stack noalloc noexec nowrite

