# Makefile for Worksheet 2 Part 2

OBJECTS = source/loader.o \
          source/kmain.o \
          source/io.o \
          source/framebuffer.o \
          source/hardware_interrupt_enabler.o \
          source/interrupt_asm.o \
          source/interrupt_handlers.o \
          source/interrupts.o \
          source/keyboard.o \
          source/pic.o

CC = gcc
CFLAGS = -I./source -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T ./source/link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso

run: os.iso
	qemu-system-i386 \
		-nographic \
		-serial mon:stdio \
		-cdrom os.iso \
		-m 32





# C files
source/kmain.o: source/kmain.c
	$(CC) $(CFLAGS) $< -o $@

source/framebuffer.o: source/framebuffer.c
	$(CC) $(CFLAGS) $< -o $@

source/interrupts.o: source/interrupts.c
	$(CC) $(CFLAGS) $< -o $@

source/keyboard.o: source/keyboard.c
	$(CC) $(CFLAGS) $< -o $@

source/pic.o: source/pic.c
	$(CC) $(CFLAGS) $< -o $@

# Assembly files
source/loader.o: source/loader.s
	$(AS) $(ASFLAGS) $< -o $@

source/io.o: source/io.s
	$(AS) $(ASFLAGS) $< -o $@

source/hardware_interrupt_enabler.o: source/hardware_interrupt_enabler.s
	$(AS) $(ASFLAGS) $< -o $@

source/interrupt_asm.o: source/interrupt_asm.s
	$(AS) $(ASFLAGS) $< -o $@

source/interrupt_handlers.o: source/interrupt_handlers.s
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -rf *.o source/*.o kernel.elf os.iso iso/boot/kernel.elf

.PHONY: all clean run os.iso
