C_SOURCES := $(shell find src -name '*.c')
ASM_SOURCES := $(shell find src/boot -name '*.asm')
C_OBJ := $(patsubst src/%.c,build/%.o,$(C_SOURCES))
ASM_OBJ := $(patsubst src/boot/%.asm,build/boot/%.o,$(ASM_SOURCES))

build/%.o: src/%.c
	mkdir -p $(@D)
	x86_64-elf-gcc -c -I src -ffreestanding $< -o $@

build/boot/%.o: src/boot/%.asm
	mkdir -p $(@D)
	nasm -f elf64 $< -o $@

build/kernel.bin: $(C_OBJ) $(ASM_OBJ)
	mkdir -p build
	x86_64-elf-ld -n -o $@ -T linker.ld $^

build/kernel.iso: build/kernel.bin
	cp build/kernel.bin iso/boot/kernel.bin
	grub-mkrescue /usr/lib/grub/i386-pc -o $@ iso

.PHONY: all
all: build/kernel.iso

.PHONY: kernel
kernel: build/kernel.bin

.PHONY: clean
clean:
	rm -rf build
