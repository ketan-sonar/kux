FLAG_ALIGN   equ 0b01
FLAG_MEMINFO equ 0b10
FLAGS        equ FLAG_ALIGN | FLAG_MEMINFO
MAGIC        equ 0x1BADB002
CHECKSUM     equ -(MAGIC + FLAGS)

section .multiboot
align 4

multiboot:
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

section .text
extern kernel_main
global _start

_start:
    mov esp, stack_top
    call kernel_main
    cli

.hlt:
    hlt
    jmp .hlt

section .bss
align 16

stack_bottom:
    resb 16 * 1024

stack_top:
