arm-none-eabi-as -march=armv7-a -mcpu=cortex-a9 src/init.s -o asm.o
arm-none-eabi-gcc -ffreestanding -Wall -Wextra  -c src/main.c -o main.o
arm-none-eabi-ld -T src/linker.ld asm.o main.o -o kernel.elf
arm-none-eabi-objcopy -j .text -O binary kernel.elf sg3mfw.bin
dd if=/dev/random of=result bs=512 count=2880
dd if=sg3mfw.bin of=result conv=notrunc
./fastboot.exe boot result font.psf