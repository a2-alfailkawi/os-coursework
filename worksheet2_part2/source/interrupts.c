#include "interrupts.h"

void interrupts_install_idt(void)
{
    // Echo task does not use hardware interrupts.
    // We keep this function so the linker is happy,
    // but we simply don't install an IDT here.
}

void interrupt_handler(struct cpu_state cpu,
                       u32int interrupt,
                       struct stack_state stack)
{
    (void)cpu;
    (void)interrupt;
    (void)stack;
    // No handling in Echo task – interrupts are never enabled.
}
