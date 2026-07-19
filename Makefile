build/kux.iso: build/kux.bin
	cp $< iso/boot
	i686-elf-grub-mkrescue -o $@ iso

build/kux.bin: build/boot.o build/kernel.o
	i686-elf-gcc -T src/linker.ld -ffreestanding -O2 -nostdlib -o $@ $^

build/boot.o: src/boot.s
	nasm -felf32 -o $@ $<

build/kernel.o: src/kernel.c
	i686-elf-gcc -c -ffreestanding -O2 -Wall -Wextra -o $@ $<

.PHONY: run
run: build/kux.iso
	qemu-system-i386 -cdrom $<

.PHONY: clean
clean:
	rm -rf build iso/boot/kux.bin
