#include "pic.h"
#include "io.h"

#define ICW1_ICW4       0x01
#define ICW1_INIT       0x10
#define ICW4_8086       0x01

void pic_remap(s32int offset1, s32int offset2)
{
    unsigned char a1, a2;
    
    // Save masks
    a1 = inb(0x21);
    a2 = inb(0xA1);
    
    // Start initialization sequence
    outb(0x20, ICW1_INIT | ICW1_ICW4);
    outb(0xA0, ICW1_INIT | ICW1_ICW4);
    
    // Set vector offsets
    outb(0x21, offset1);
    outb(0xA1, offset2);
    
    // Tell Master PIC that there is a slave PIC at IRQ2
    outb(0x21, 4);
    // Tell Slave PIC its cascade identity
    outb(0xA1, 2);
    
    // Set mode
    outb(0x21, ICW4_8086);
    outb(0xA1, ICW4_8086);
    
    // Restore saved masks
    outb(0x21, a1);
    outb(0xA1, a2);
}

void pic_acknowledge(u32int interrupt)
{
    if (interrupt >= 40) {
        // Send EOI to slave
        outb(0xA0, 0x20);
    }
    // Send EOI to master
    outb(0x20, 0x20);
}