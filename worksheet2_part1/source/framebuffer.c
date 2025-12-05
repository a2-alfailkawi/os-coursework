#include "framebuffer.h"

#define FB_WIDTH 80
#define FB_HEIGHT 25


static unsigned int fb_cursor = 0;


static unsigned char fb_fg = FB_WHITE;
static unsigned char fb_bg = FB_BLACK;

void fb_set_color(unsigned char fg, unsigned char bg) {
    fb_fg = fg;
    fb_bg = bg;
}

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    char *fb = (char *) FB_ADDRESS;
    fb[i * 2]     = c;
    fb[i * 2 + 1] = (bg << 4) | (fg & 0x0F);
}

void fb_move_cursor(unsigned short pos) {
    outb(0x3D4, 14);
    outb(0x3D5, (pos >> 8) & 0xFF);

    outb(0x3D4, 15);
    outb(0x3D5, pos & 0xFF);
    fb_cursor = pos;
}

void fb_move(unsigned short x, unsigned short y) {
    if (x >= FB_WIDTH)  x = FB_WIDTH - 1;
    if (y >= FB_HEIGHT) y = FB_HEIGHT - 1;

    fb_cursor = y * FB_WIDTH + x;
    fb_move_cursor((unsigned short) fb_cursor);
}


void fb_write_char(char c) {
    if (c == '\n') {
        fb_cursor = ((fb_cursor / FB_WIDTH) + 1) * FB_WIDTH;
    } else {
        fb_write_cell(fb_cursor, c, fb_fg, fb_bg);
        fb_cursor++;
    }

    if (fb_cursor >= FB_WIDTH * FB_HEIGHT) {
        fb_cursor = 0;
    }

    fb_move_cursor((unsigned short) fb_cursor);
}

void fb_write_string(const char *str) {
    unsigned int i = 0;
    while (str[i] != 0) {
        fb_write_char(str[i]);
        i++;
    }
}

void fb_clear() {
    for (unsigned int i = 0; i < FB_WIDTH * FB_HEIGHT; i++) {
        fb_write_cell(i, ' ', FB_WHITE, FB_BLACK);
    }
    fb_cursor = 0;
    fb_move_cursor(0);
}
