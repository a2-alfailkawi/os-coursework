global load_idt

; load_idt - Loads the interrupt descriptor table (IDT).
; stack: [esp + 4] the address of the first entry in the IDT
;        [esp    ] the return address
load_idt:
    mov eax, [esp + 4]    ; get the pointer to the IDT structure
    lidt [eax]            ; load the IDT
    ret
