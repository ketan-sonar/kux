#include <stdint.h>
#include <stddef.h>

#include "print.h"

#define NUM_COLS 80
#define NUM_ROWS 25

static uint16_t * const buffer = (uint16_t *)0xB8000;
static size_t row = 0, col = 0;
static uint8_t color; // zero-initialized which makes it white-on-black

static void clear_row(size_t row) {
    for (size_t col = 0; col < NUM_COLS; col++) {
        buffer[col + NUM_COLS * row] = vga_entry(' ', color);
    }
}

void print_clear() {
    for (size_t i = 0; i < NUM_ROWS; i++) {
        clear_row(i);
    }
}

static void print_newline() {
    col = 0;
    if (row < NUM_ROWS - 1) {
        row++;
        return;
    }
    for (size_t i = 0; i < (NUM_ROWS - 1) * NUM_COLS; i++) {
        buffer[i] = buffer[i + NUM_COLS];
    }
    clear_row(NUM_ROWS - 1);
}

void print_char(char c) {
    if (c == '\n') {
        print_newline();
        return;
    }
    if (col >= NUM_COLS) {
        print_newline();
    }
    buffer[col + NUM_COLS * row] = vga_entry((unsigned char)c, color);
    col++;
}

void print_str(const char *s) {
    while (*s) print_char(*s++);
}

void print_set_color(vga_color fg, vga_color bg) {
    color = vga_entry_color(fg, bg);
}
