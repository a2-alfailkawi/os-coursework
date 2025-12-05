global loader          ; entry symbol for the linker
extern kernel_main     ; C function we will call

; Multiboot header constants
MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0
CHECKSUM     equ -(MAGIC_NUMBER + FLAGS)

section .text
    align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

; entry point (defined in link.ld with ENTRY(loader))
loader:
    ; set up a simple stack
    mov esp, stack_top

    ; call C code
    call kernel_main

.hang:
    jmp .hang           ; if C returns, just loop forever


section .bss
    align 16
stack_bottom:
    resb 16384          ; 16 KB stack space
stack_top:
