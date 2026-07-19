#include "tty.h"
#include "string.h"

static size_t row;
static size_t col;
static uint8_t color;
static uint16_t *buffer = (uint16_t *)VGA_MEMORY;

static uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg)
{
    return fg | bg << 4;
}

static uint16_t vga_entry(unsigned char uc, uint8_t color)
{
    return (uint16_t)uc | (uint16_t)color << 8;
}

void tty_init(void)
{
    row = 0;
    col = 0;
    color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
    for (size_t y = 0; y < VGA_HEIGHT; ++y) {
        for (size_t x = 0; x < VGA_WIDTH; ++x) {
            const size_t i = y * VGA_WIDTH + x;
            buffer[i] = vga_entry(' ', color);
        }
    }
}

void tty_set_color(uint8_t c)
{
    color = c;
}

void tty_put_char_at(char c, uint8_t color, size_t x, size_t y)
{
    const size_t i = y * VGA_WIDTH + x;
    buffer[i] = vga_entry(c, color);
}

void tty_put_new_line(void)
{
    if (row == VGA_HEIGHT - 1) {
        for (size_t y = 1; y < VGA_HEIGHT; ++y) {
            for (size_t x = 0; x < VGA_WIDTH; ++x) {
                const size_t prev = (y - 1) * VGA_WIDTH + x;
                const size_t curr = y * VGA_WIDTH + x;
                buffer[prev] = buffer[curr];
            }
        }
        for (size_t x = 0; x < VGA_WIDTH; ++x) {
            const size_t i = row * VGA_WIDTH + x;
            buffer[i] = vga_entry(' ', color);
        }
    } else {
        ++row;
    }
    col = 0;
}

void tty_put_char(char c)
{
    if (c == '\n') {
        tty_put_new_line();
        return;
    }
    tty_put_char_at(c, color, col, row);
    if (++col == VGA_WIDTH) {
        col = 0;
        tty_put_new_line();
    }
}

void tty_put_n_chars(const char *chars, size_t n)
{
    for (size_t i = 0; i < n; ++i) tty_put_char(chars[i]);
}

void tty_put_str(const char *str)
{
    tty_put_n_chars(str, strlen(str));
}
