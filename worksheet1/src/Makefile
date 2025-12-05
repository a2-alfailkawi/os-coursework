# ===== Worksheet 1 Makefile =====

NASM      = nasm
CC        = gcc
NASMFLAGS = -f elf
CFLAGS    = -m32 -c
LDFLAGS   = -m32 -no-pie

# Build everything
all: task1 task1_2 task2 task2_array

# ---------- Common objects ----------
asm_io.o: asm_io.asm
	$(NASM) $(NASMFLAGS) asm_io.asm -o asm_io.o

driver.o: driver.c
	$(CC) $(CFLAGS) driver.c -o driver.o

# ---------- Task 1 ----------
task1.o: task1.asm asm_io.inc
	$(NASM) $(NASMFLAGS) task1.asm -o task1.o

task1: task1.o asm_io.o driver.o
	$(CC) $(LDFLAGS) driver.o task1.o asm_io.o -o task1

# ---------- Task 1.2 ----------
task1_2.o: task1_2.asm asm_io.inc
	$(NASM) $(NASMFLAGS) task1_2.asm -o task1_2.o

task1_2: task1_2.o asm_io.o driver.o
	$(CC) $(LDFLAGS) driver.o task1_2.o asm_io.o -o task1_2

# ---------- Task 2 (input / validation) ----------
task2.o: task2.asm asm_io.inc
	$(NASM) $(NASMFLAGS) task2.asm -o task2.o

task2: task2.o asm_io.o driver.o
	$(CC) $(LDFLAGS) driver.o task2.o asm_io.o -o task2

# ---------- Task 2 (array / range) ----------
task2_array.o: task2_array.asm asm_io.inc
	$(NASM) $(NASMFLAGS) task2_array.asm -o task2_array.o

task2_array: task2_array.o asm_io.o driver.o
	$(CC) $(LDFLAGS) driver.o task2_array.o asm_io.o -o task2_array

# ---------- Utility ----------
.PHONY: all clean
clean:
	rm -f *.o task1 task1_2 task2 task2_array
