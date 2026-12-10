nasm -f bin mbr.asm -o mbr.bin
qemu-system-i386 -fda mbr.bin