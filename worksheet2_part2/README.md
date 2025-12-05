📄 README – Worksheet 2 (Tasks 1, 2, and 3)
Name: Abdulrahman Alfailakawi
Module: Computer and Network Systems
Worksheet: 2 – Low-Level OS Development
📝 Task 1 – Framebuffer Output
What I did

In Task 1, I implemented basic framebuffer printing.
The goal was to display simple text on the screen by writing directly to video memory at address 0xB8000.

I created functions such as:

fb_move_cursor()

fb_write_cell()

fb_print()

These functions let the OS print characters on the screen without relying on any external libraries.

What I learned

How text-mode video memory works

How characters and colour attributes are written to VRAM

How to position the cursor on screen manually

📸 Screenshot (![alt text](part2_task1.png))

(Place your screenshot of the “Hello World” or framebuffer output here)

📝 Task 2 – Serial I/O (Echo Mode)
What I did

In Task 2, I enabled serial communication using the COM1 port (0x3F8).
The OS can now read characters from the serial input and immediately echo them back.

I implemented:

serial_configure_baud()

serial_configure_line()

serial_read_char()

serial_write_char()

In kmain.c, I added a loop that waits for the user to type something, then prints it back to both:

✔️ serial monitor (stdout)
✔️ framebuffer screen

This creates an echo mode, where whatever the user types is displayed back.

What I learned

How UART works

How to configure serial port registers

How polling mode works to wait for input

How to combine framebuffer + serial output

📸 Screenshot (![alt text](part2_task2.png))

(Insert your QEMU serial echo screenshot here)

📝 Task 3 – Keyboard Interrupts + Simple Shell
What I did

Task 3 was the biggest part.
I implemented keyboard interrupts (IRQ1) using:

Interrupt Descriptor Table (IDT)

PIC remapping

Assembly ISR stubs

A C interrupt handler

Whenever a key is pressed:

Keyboard sends scancode to port 0x60

IRQ1 triggers interrupt vector 33

My assembly ISR calls the C handler

The scancode is translated into ASCII

The character appears on the framebuffer

The shell receives the character

Simple Shell

After the interrupts were working, I created a small command shell with the prompt:

myos>


Supported commands:

Command	Description
help	Shows available commands
clear	Clears the screen
version	Displays OS version
echo <text>	Prints back the provided text
(Other text)	Shows “Unknown command”
What I learned

How hardware interrupts work in a real OS

How the IDT is built and loaded

How to write assembly ISR wrappers

How to design a small command parser

How OS input/output is built from scratch

📸 Screenshot (Task 3 Shell + Interrupt Demo Here)

(![alt text](part2_task3.png))