# kux

Minimal x86-64 hobby kernel with VGA text-mode output.

## Build

```sh
make          # build/kernel.bin + build/kernel.iso
make kernel   # link only, skip ISO
make clean    # remove build/
```

Or via Docker (no toolchain needed):

```sh
docker build -t kux-builder .
docker run --rm -v $(pwd):/root/env kux-builder
```

## Run

```sh
qemu-system-x86_64 -cdrom build/kernel.iso
```

## Structure

```
├── src/
│   ├── kernel.c              — entry point
│   ├── print.c / print.h     — VGA text-mode driver
│   └── boot/
│       ├── header.asm        — Multiboot2 header
│       ├── start.asm         — 32-bit → 64-bit bootstrap
│       └── long_mode.asm     — 64-bit entry, calls kernel_main
├── linker.ld                 — link script
├── iso/                      — ISO boot directory
├── build/                    — output artifacts
├── Dockerfile                — reproducible build env
└── Makefile
```

## How it works

1. GRUB loads the kernel via Multiboot2 and jumps to `start` (32-bit)
2. Checks for CPUID, long mode, sets up page tables with 2MiB huge pages
3. Enables PAE and long mode, loads a minimal GDT, jumps to 64-bit
4. Clears segment registers, calls `kernel_main`
5. Prints "Hello, World!" to the VGA framebuffer
