ASM = nasm
ASMFLAGS = -f elf

CC = gcc
CFLAGS = -m32 -ffreestanding -fno-stack-protector -nostdlib -c

LD = ld
LDFLAGS = -T ./source/link.ld -melf_i386

ISO = os.iso


OBJS = loader.o kernel.o framebuffer.o io.o

all: kernel.elf iso

kernel.elf: $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -o kernel.elf

loader.o: source/loader.asm
	$(ASM) $(ASMFLAGS) source/loader.asm -o loader.o

kernel.o: source/kernel.c
	$(CC) $(CFLAGS) source/kernel.c -o kernel.o

framebuffer.o: source/framebuffer.c
	$(CC) $(CFLAGS) source/framebuffer.c -o framebuffer.o

io.o: source/io.c
	$(CC) $(CFLAGS) source/io.c -o io.o

iso: kernel.elf
	mkdir -p iso/boot
	mkdir -p iso/boot/grub
	cp kernel.elf iso/boot/
	cp /opt/os/stage2_eltorito iso/boot/grub/
	# menu.lst already exists
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o $(ISO) iso
run:
	qemu-system-i386 \
	    -display curses \
	    -monitor telnet:localhost:45421,server,nowait \
	    -serial mon:stdio \
	    -boot d -cdrom os.iso \
	    -m 32 -d cpu -D logQ.txt




clean:
	rm -f *.o kernel.elf os.iso

