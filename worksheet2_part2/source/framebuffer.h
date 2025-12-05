#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "type.h"

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_move_cursor(unsigned short pos);
void fb_write_str(const char* str);
void fb_clear_screen();
void fb_backspace(void);
void fb_newline(void);
void fb_write_char(unsigned char c);
#endif
