run: boot.asm
	qemu-system-i386 -fda build/boot.bin
boot.asm:
	nasm -f bin src/UntitledBoot-First-Loader/boot.asm -o build/boot.bin