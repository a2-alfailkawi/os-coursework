#include "framebuffer.h"

int sum_of_three(int a, int b, int c) {
    return a + b + c;
}

int multiply_two(int x, int y) {
    return x * y;
}

int max_of_two(int a, int b) {
    return (a > b) ? a : b;
}

// helper بسيط لكتابة عدد عشري بدون stdio
static void fb_write_dec(int n) {
    char buf[16];
    int i = 0;

    if (n == 0) {
        fb_write_string("0");
        return;
    }

    if (n < 0) {
        fb_write_string("-");
        n = -n;
    }

    while (n > 0 && i < 15) {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    }

    // نعكس الأرقام
    while (i > 0) {
        fb_write_char(buf[--i]);  // نستخدم نفس الهيلبر من framebuffer.c
    }
}

void kernel_main() {
    fb_clear();

    int s  = sum_of_three(5, 10, 15);   // 30
    int m  = multiply_two(3, 7);        // 21
    int mx = max_of_two(20, 35);        // 35

    fb_write_string("Testing C functions:\n");

    fb_write_string("sum_of_three(5,10,15) = ");
    fb_write_dec(s);
    fb_write_string("\n");

    fb_write_string("multiply_two(3,7)     = ");
    fb_write_dec(m);
    fb_write_string("\n");

    fb_write_string("max_of_two(20,35)     = ");
    fb_write_dec(mx);
    fb_write_string("\n");
}
