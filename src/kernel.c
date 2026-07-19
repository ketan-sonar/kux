#include "tty.h"

void kernel_main(void)
{
    tty_init();
    tty_put_str("Welcome to Kux!\n");
    tty_put_str("$ ");
}
