#include "io.h"
#include "framebuffer.h"
#include "type.h"

#define MAX_LINE 128



static inline int my_strlen(const char* s)
{
    int len = 0;
    while (*s++) len++;
    return len;
}


static  int my_strncmp(const char *a, const char *b, int n)
{
    for (int i = 0; i < n; i++)
    {
        if (a[i] != b[i] || a[i] == 0 || b[i] == 0)
            return (unsigned char)a[i] - (unsigned char)b[i];
    }
    return 0;
}



static void serial_init(void)
{
    unsigned short port = 0x3F8;

    outb(port + 1, 0x00);    // Disable all interrupts
    outb(port + 3, 0x80);    // Enable DLAB
    outb(port + 0, 0x03);    // 38400 baud (low byte)
    outb(port + 1, 0x00);    // high byte
    outb(port + 3, 0x03);    // 8 bits, no parity, one stop bit
    outb(port + 2, 0xC7);    // Enable FIFO, clear them, 14-byte threshold
    outb(port + 4, 0x0B);    // IRQs enabled, RTS/DSR set
}


static void serial_write_char(char c)
{
    unsigned short port = 0x3F8;

    while ((inb(port + 5) & 0x20) == 0);
    outb(port, c);
}


static void serial_write(const char *s)
{
    while (*s)
        serial_write_char(*s++);
}


static void serial_println(const char *s)
{
    serial_write(s);
    serial_write("\r\n");
}


static void serial_clear_screen(void)
{
    serial_write("\x1b[2J"); // clear screen
    serial_write("\x1b[H");  // move cursor to home
}


static char serial_read_char(void)
{
    unsigned short port = 0x3F8;

    
    while ((inb(port + 5) & 0x01) == 0)
    

    return inb(port);
}


static void readline(char *buf, int size)
{
    int i = 0;

    while (i < size - 1)
    {
        char c = serial_read_char();   

        if (c == '\r' || c == '\n')
        {
            serial_write("\r\n");
            break;
        }

       
        serial_write_char(c);

        buf[i++] = c;
    }

    buf[i] = 0;
}



static void shell_help(void)
{
    serial_println("Available commands:");
    serial_println("  echo [text]  - Display text");
    serial_println("  clear        - Clear the screen");
    serial_println("  help         - Show this help message");
    serial_println("  version      - Show OS version");
}

static void shell_clear(void)
{
    serial_clear_screen();
}

static void shell_version(void)
{
    serial_println("MyOS Version 2.0");
    serial_println("Mia San Mia");
}

static void shell_handle_command(const char *cmd)
{
    if (cmd[0] == 0)
        return;

    if (my_strncmp(cmd, "help", 4) == 0 && cmd[4] == 0)
    {
        shell_help();
    }
    else if (my_strncmp(cmd, "clear", 5) == 0 && cmd[5] == 0)
    {
        shell_clear();
    }
    else if (my_strncmp(cmd, "version", 7) == 0 && cmd[7] == 0)
    {
        shell_version();
    }
    else if (my_strncmp(cmd, "echo ", 5) == 0)
    {
       
        serial_println(cmd + 5);
    }
    else
    {
        serial_write("Unknown command: ");
        serial_println(cmd);
        serial_println("Type 'help' for available commands.");
    }
}



void kernel_main(void)
{
    
    fb_clear_screen();
    fb_write_str("=== Task 3 Echo Demo (framebuffer banner) ===\n");

  
    serial_init();

  
    serial_clear_screen();

    serial_println("=== MyOS Shell ===");
    serial_println("Type 'help' for available commands.\r\n");

    char line[MAX_LINE];

    while (1)
    {
        serial_write("myos> ");
        readline(line, MAX_LINE);    
        shell_handle_command(line);   
    }
}
