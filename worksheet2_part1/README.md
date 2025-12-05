✅ Task 1 – Adding and Testing C Functions
Description

In this task, I created three C functions in kernel.c and printed their results using the framebuffer API:

sum_of_three(int a, int b, int c)

multiply_two(int x, int y)

max_of_two(int x, int y)

These functions were compiled into the kernel and executed after the bootloader transferred control to the OS.

Output

Expected output:

Testing C functions:
sum_of_three(5,10,15) = 30
multiply_two(3,7)     = 21
max_of_two(20,35)     = 35

What I learned

How the kernel executes C code in protected mode.

How to extend the kernel by adding new functions.

How framebuffer character printing works internally.

📸 Screenshot (place here): ![alt text](task1_part1(CAFEBABE).png)



✅ Task 2 – Running QEMU with Monitor + Telnet
Description

In this task, I built the OS ISO using:

make iso


Then I launched QEMU using curses mode and a telnet monitor:

qemu-system-i386 \
  -display curses \
  -monitor telnet:localhost:45454,server,nowait \
  -serial mon:stdio \
  -boot d -cdrom os.iso \
  -m 32 -d cpu -D logQ.txt


After launching the OS, I connected to the QEMU monitor using:

telnet localhost 45454


This allowed interaction with the VM while curses mode was active.

What I learned

How to use curses mode to run QEMU without a GUI.

How telnet gives access to the QEMU monitor.

How to debug QEMU and kill stuck processes.

📸 Screenshot (place here): ![alt text](task2_part1.png)


✅ Task 3 – Framebuffer API Testing
Description

I tested the framebuffer driver by printing text directly to the screen.
After the C functions from Task 1 printed successfully, I added a confirmation message:

Framebuffer API is working!


This test confirmed that:

framebuffer cursor movement works,

characters are drawn correctly to memory at 0xB8000,

screen alignment and spacing are correct.

What I learned

How low-level text rendering works in a real OS.

How direct memory access is used to display characters.

Why separating drivers (I/O, framebuffer, kernel) is important.

📸 Screenshot (place here): ![alt text](task3_part1.png)

