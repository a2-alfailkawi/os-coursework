%include "asm_io.inc"

segment .data
    msg_sum     db "Sum of array = ", 0
    msg_range   db "Sum of range = ", 0

segment .bss
    arr     resd 100    ; array of 100 ints
    sum     resd 1      ; total sum
    sum_r   resd 1      ; range sum

segment .text
    global asm_main

asm_main:
    ; -----------------------------
    ; 1) Fill arr with values 1..100
    ; -----------------------------
    mov ecx, 0              ; index = 0
fill_loop:
    cmp ecx, 100
    jge sum_loop_start      ; if ecx >= 100, stop filling

    mov eax, ecx
    add eax, 1              ; eax = ecx + 1  -> values 1..100
    mov [arr + ecx*4], eax  ; arr[ecx] = eax

    inc ecx
    jmp fill_loop

    ; -----------------------------
    ; 2) Sum all 100 elements
    ; -----------------------------
sum_loop_start:
    mov ecx, 0
    mov eax, 0              ; total = 0
sum_loop:
    cmp ecx, 100
    jge show_sum            ; if ecx >= 100, done

    add eax, [arr + ecx*4]  ; total += arr[ecx]
    inc ecx
    jmp sum_loop

show_sum:
    mov [sum], eax          ; save total

    ; print "Sum of array = " + total
    mov eax, msg_sum
    call print_string
    mov eax, [sum]
    call print_int
    call print_nl

    ; -----------------------------
    ; 3) Sum range 20..50 (inclusive)
    ;    indices 19..49
    ; -----------------------------
    mov ecx, 19             ; start at index 19 (value 20)
    mov eax, 0
range_loop:
    cmp ecx, 50
    jge show_range          ; when ecx == 50, stop (we summed up to index 49)

    add eax, [arr + ecx*4]  ; sum_r += arr[ecx]
    inc ecx
    jmp range_loop

show_range:
    mov [sum_r], eax

    mov eax, msg_range
    call print_string
    mov eax, [sum_r]
    call print_int
    call print_nl

    ret

section .note.GNU-stack noalloc noexec nowrite

