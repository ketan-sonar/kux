#include <stddef.h>
#include <stdint.h>

enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_WHITE = 15,
};

static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg)
{
    return fg | bg << 4;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color)
{
    return (uint16_t)uc | (uint16_t)color << 8;
}

size_t strlen(const char *str)
{
    size_t len = 0;
    while (str[len]) ++len;
    return len;
}

void ltoa(char *buf, size_t len, uint64_t n)
{
    char *cur = buf + len - 1;
    while (n && len) {
        int d = n % 10;
        *cur-- = d + '0';
        --len;
        n /= 10;
    }
    while (len) {
        *cur-- = ' ';
        --len;
    }
}

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

size_t term_row;
size_t term_col;
uint8_t term_color;
uint16_t *term_buffer = (uint16_t *)VGA_MEMORY;

void term_init(void)
{
    term_row = 0;
    term_col = 0;
    term_color = vga_entry_color(VGA_COLOR_GREEN, VGA_COLOR_BLACK);
    for (size_t y = 0; y < VGA_HEIGHT; ++y) {
        for (size_t x = 0; x < VGA_WIDTH; ++x) {
            const size_t i = y * VGA_WIDTH + x;
            term_buffer[i] = vga_entry(' ', term_color);
        }
    }
}

void term_set_color(uint8_t color)
{
    term_color = color;
}

void term_put_char_at(char c, uint8_t color, size_t x, size_t y)
{
    const size_t i = y * VGA_WIDTH + x;
    term_buffer[i] = vga_entry(c, color);
}

void term_put_new_line(void)
{
    if (term_row == VGA_HEIGHT - 1) {
        for (size_t y = 1; y < VGA_HEIGHT; ++y) {
            for (size_t x = 0; x < VGA_WIDTH; ++x) {
                const size_t prev = (y - 1) * VGA_WIDTH + x;
                const size_t curr = y * VGA_WIDTH + x;
                term_buffer[prev] = term_buffer[curr];
            }
        }
        for (size_t x = 0; x < VGA_WIDTH; ++x) {
            const size_t i = term_row * VGA_WIDTH + x;
            term_buffer[i] = vga_entry(' ', term_color);
        }
    } else {
        ++term_row;
    }
    term_col = 0;
}

void term_put_char(char c)
{
    if (c == '\n') {
        term_put_new_line();
        return;
    }
    term_put_char_at(c, term_color, term_col, term_row);
    if (++term_col == VGA_WIDTH) {
        term_col = 0;
        term_put_new_line();
    }
}

void term_put_n_chars(const char *chars, size_t n)
{
    for (size_t i = 0; i < n; ++i) term_put_char(chars[i]);
}

void term_put_str(const char *str)
{
    term_put_n_chars(str, strlen(str));
}

void kernel_main(void)
{
    term_init();
    term_put_str("Welcome to Kux!\n");
    term_put_str("$ ");
}
