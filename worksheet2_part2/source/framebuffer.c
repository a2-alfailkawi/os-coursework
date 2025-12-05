#include "framebuffer.h"
#include "io.h"
#include "type.h"

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5

#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

#define FB_NUM_COLS 80
#define FB_NUM_ROWS 25

static unsigned short cursor_pos = 0;

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    volatile char* fb = (char*)0x000B8000;
    fb[i * 2]     = c;
    fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_move_cursor(unsigned short pos) {
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,    (pos >> 8) & 0xFF);

    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    pos & 0xFF);
}

void fb_clear_screen(void) {
    for (int i = 0; i < FB_NUM_COLS * FB_NUM_ROWS; i++) {
        fb_write_cell(i, ' ', LIGHT_GREY, BLACK);
    }
    cursor_pos = 0;
    fb_move_cursor(cursor_pos);
}

void fb_backspace(void) {
    if (cursor_pos == 0) {
        return;
    }

    cursor_pos--;
    fb_write_cell(cursor_pos, ' ', LIGHT_GREY, BLACK);
    fb_move_cursor(cursor_pos);
}

void fb_newline(void) {
    cursor_pos = (cursor_pos / FB_NUM_COLS + 1) * FB_NUM_COLS;

    if (cursor_pos >= FB_NUM_COLS * FB_NUM_ROWS) {
        cursor_pos = 0;
    }

    fb_move_cursor(cursor_pos);
}

void fb_write_char(unsigned char c) {
    if (c == '\n') {
        fb_newline();
        return;
    }

    if (c == '\b') {
        fb_backspace();
        return;
    }

    fb_write_cell(cursor_pos, (char)c, LIGHT_GREY, BLACK);
    cursor_pos++;

    if (cursor_pos >= FB_NUM_COLS * FB_NUM_ROWS) {
        cursor_pos = 0;
    }

    fb_move_cursor(cursor_pos);
}

void fb_write_str(const char* str) {
    while (*str) {
        fb_write_char((unsigned char)*str++);
    }
}
