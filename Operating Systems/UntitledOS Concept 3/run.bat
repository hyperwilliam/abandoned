@echo off
echo Building UntitledOS!
echo.
mkdir build
echo Assembling bootloader...
nasm -f bin src/boot/mbr.asm -o build/mbr.bin
nasm -f bin src/boot/boot.asm -o build/boot.bin
echo ...Finished!

echo do smth here i guess

echo Finished Build!
dd if=/dev/zero of=build/boot.raw bs=512 count=5
dd if=build/mbr.bin of=build/boot.raw conv=notrunc
dd if=build/boot.bin of=build/boot.raw seek=1 conv=notrunc
echo RAW bootloader image was added to build/boot.raw
echo Now cleaning up!
rm build/mbr.bin
rm build/boot.bin

qemu-system-i386 -fda build/boot.raw -debugcon stdio --no-shutdown --no-reboot