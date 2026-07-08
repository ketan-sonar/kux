#include "print.h"

void kernel_main() {
    print_clear();
    print_set_color(VGA_GREEN, VGA_BLACK);
    print_str("Hello, World!");
}
