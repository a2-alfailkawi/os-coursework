#ifndef INCLUDE_INTERRUPTS
#define INCLUDE_INTERRUPTS

#include "type.h"

/* Pointer to the IDT itself (used by lidt) */
struct IDT
{
    u16int size;
    u32int address;
} __attribute__((packed));

/* One entry in the IDT */
struct IDTDescriptor {
    u16int offset_low;        // bits 0..15 of handler address
    u16int segment_selector;  // code segment selector
    u8int  reserved;          // must be 0
    u8int  type_and_attr;     // type + flags
    u16int offset_high;       // bits 16..31 of handler address
} __attribute__((packed));

/* CPU state as pushed by interrupt_asm.s before calling interrupt_handler */
struct cpu_state {
    u32int eax;
    u32int ebx;
    u32int ecx;
    u32int edx;
    u32int ebp;
    u32int esi;
    u32int edi;
} __attribute__((packed));

/* Stack state pushed automatically by the CPU on interrupt */
struct stack_state {
    u32int error_code;
    u32int eip;
    u32int cs;
    u32int eflags;
} __attribute__((packed));

/* C-side common interrupt handler (called from ASM) */
void interrupt_handler(struct cpu_state cpu,
                       u32int interrupt,
                       struct stack_state stack);

/* Set up IDT and PIC for keyboard IRQ (Task 3) */
void interrupts_install_idt(void);

/* ASM wrappers */
void load_idt(struct IDT* idt_ptr);
void interrupt_handler_33(void);

#endif
