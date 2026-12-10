#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "multiboot.h"

/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

/* Hardware text mode color constants. */
enum vga_color {
	VGA_COLOR_BLACK = 0,
	VGA_COLOR_BLUE = 1,
	VGA_COLOR_GREEN = 2,
	VGA_COLOR_CYAN = 3,
	VGA_COLOR_RED = 4,
	VGA_COLOR_MAGENTA = 5,
	VGA_COLOR_BROWN = 6,
	VGA_COLOR_LIGHT_GREY = 7,
	VGA_COLOR_DARK_GREY = 8,
	VGA_COLOR_LIGHT_BLUE = 9,
	VGA_COLOR_LIGHT_GREEN = 10,
	VGA_COLOR_LIGHT_CYAN = 11,
	VGA_COLOR_LIGHT_RED = 12,
	VGA_COLOR_LIGHT_MAGENTA = 13,
	VGA_COLOR_LIGHT_BROWN = 14,
	VGA_COLOR_WHITE = 15,
};

static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg) 
{
	return fg | bg << 4;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) 
{
	return (uint16_t) uc | (uint16_t) color << 8;
}

size_t strlen(const char* str) 
{
	size_t len = 0;
	while (str[len])
		len++;
	return len;
}

#define VGA_WIDTH   80
#define VGA_HEIGHT  25
#define VGA_MEMORY  0xB8000 

#define IO_PORT 0x378
#define ENABLE_PARALELL true

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

void terminal_initialize(void) 
{
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);
	
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
}

void terminal_setcolor(uint8_t color) 
{
	terminal_color = color;
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) 
{
	const size_t index = y * VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
}

/* void terminal_putchar(char c)
{
	terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
	if (++terminal_column == VGA_WIDTH) {
		terminal_column = 0;
		if (++terminal_row == VGA_HEIGHT)
			terminal_row = 0;
	}
}*/

static inline void outb(unsigned short port, unsigned char val)
{
	__asm__ volatile ( "outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
	/* There's an outb %al, $imm8 encoding, for compile-time constant port numbers that fit in 8b. (N constraint).
	 * Wider immediate constants would be truncated at assemble-time (e.g. "i" constraint).
	 * The  outb  %al, %dx  encoding is the only option for all other cases.
	 * %1 expands to %dx because  port  is a uint16_t.  %w1 could be used if we had the port number a wider C type */
}

static inline uint8_t inb(unsigned short port)
{
	uint8_t ret;
	__asm__ volatile ( "inb %w1, %b0"
	: "=a"(ret)
	: "Nd"(port)
	: "memory");
	return ret;
}

void terminal_putchar(char c) {
	if (!ENABLE_PARALELL) {
		return;
	}
	unsigned char control;
	while((!inb(IO_PORT + 1)) & 0x80) {
		outb(0x80, 0);
	}
	outb(IO_PORT, (unsigned char)c);
	control = inb(IO_PORT + 2);
	outb(IO_PORT + 2, control | 1);
	outb(0x80, 0);
	outb(IO_PORT + 2, control);

	while((!inb(IO_PORT + 1)) & 0x80) {
		outb(0x80, 0);
	}
}

void terminal_write(const char* data, size_t size) 
{
	for (size_t i = 0; i < size; i++)
		terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) 
{
	terminal_write(data, strlen(data));
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
}

void write_number(unsigned int uint) {
	const char index[10] = {'0','1','2','3','4','5','6','7','8','9'};
	unsigned char indexes[9];
	unsigned char i = 0;
	for (unsigned char i = 0; i < 9; i++) {
		indexes[i] = 0;
	}
	while(uint != 0) {
		indexes[i] = uint % 10;
		uint /= 10;
		i++;
	}


	bool printmore = false;
	for (unsigned char i = 9; i != 0; i--) {
		if ((indexes[i] != 0) || printmore) {
			printmore = true;
			terminal_putchar(index[indexes[i]]);
		}
	}
		terminal_putchar(index[indexes[0]]);
}
struct color {
	uint8_t r;
	uint8_t g;
	uint8_t b;
};

void drawGIF(uint16_t x, uint16_t y, uint16_t h, uint16_t w, unsigned char* data) {
uint16_t word;

}
void kernel_main(multiboot_info_t* mbptr, uint32_t multiboot)
{
	terminal_initialize();
	terminal_writestring("Output to the parallel port?");
	terminal_writestring("Nice.");
	if (multiboot != 0x2BADB002) {
		terminal_writestring("ERROR: Bootloader Is Not MultiBoot!");
		while(true) {

		}
	}

	if (mbptr->mods_count != 1) {
		terminal_writestring("ERROR: Modules Count is abnormal!");
		while(true) {

		}
	}
	if (mbptr->framebuffer_width != 320) {
		terminal_writestring("ERROR: framebuffer width is abnormal!");
		while(true) {

		}
	}
	if (mbptr->framebuffer_height != 200) {
		terminal_writestring("ERROR: framebuffer height is abnormal!");
		while(true) {

		}
	}
	if (mbptr->framebuffer_bpp != 24) {
		terminal_writestring("ERROR: framebuffer bpp is abnormal!");
		while(true) {

		}
	}
	if (mbptr->framebuffer_type != 1) {
		terminal_writestring("ERROR: framebuffer is not RGB!");
		while(true) {

		}
	}
	uint32_t fb_pointer = (uint32_t)mbptr->framebuffer_addr;
	uint32_t* gif_pointer = (uint32_t*) mbptr->mods_addr;
	uint8_t* gif_buffer = (uint8_t*)*gif_pointer;
	struct color* framebuffer = (struct color*)fb_pointer;
	// lets get straight to the point. the FRAMEBUFFER is set up, the GIF is loaded!
	const char* header = "GIF89a";
	const char* text_no_scr = "GIF Header: ";
	terminal_write(text_no_scr, strlen(text_no_scr));
	for (unsigned char i = 0; i < 6; i++) {
		//terminal_putchar(header[i]);
		terminal_putchar(gif_buffer[i]);
		if (header[i] != gif_buffer[i]) {
			terminal_writestring("ERROR: header for GIF is abnormal!");
			while(true) {

			}
		}
	}
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
	terminal_writestring("GIF Header Matches!");
	uint16_t vid_x;
	uint16_t vid_y;
	vid_x = gif_buffer[6] + (gif_buffer[7] << 8);
	vid_y = gif_buffer[8] + (gif_buffer[9] << 8);
	const char* vid_x_str = "GIF Width: ";
	terminal_write(vid_x_str, strlen(vid_x_str));
	write_number(vid_x);
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
	const char* vid_y_str = "GIF Height: ";
	terminal_write(vid_y_str, strlen(vid_y_str));
	write_number(vid_y);
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
	uint8_t gifflag = gif_buffer[10];
	if (!(gifflag & 0x80)) {
		terminal_writestring("ERROR: GIF Does not have GCT!");
		while(true) {

		}
	}
	uint8_t gifCRes = (gifflag & 0b01110000) >> 4;
	uint8_t  gctentries = (gifCRes + 1) << 1;
	const char* vid_gct_str = "GIF GCT Entries: ";
	terminal_write(vid_gct_str, strlen(vid_gct_str));
	write_number(gctentries);
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
	terminal_writestring("Mapping Global Color Table!");
	struct color GCT[gctentries];
	for (unsigned short i = 0; i < gctentries; i++) {
		GCT[i].b = gif_buffer[0xD + (i * 3)];
		GCT[i].g = gif_buffer[0xE + (i * 3)];
		GCT[i].r = gif_buffer[0xF + (i * 3)];
	}
	uint32_t gif_base = (0xD) + (gctentries * 3);
	while (true) {
		if (gif_buffer[gif_base] == 0x21) {
			terminal_writestring("Well There is an extension here.");
			switch(gif_buffer[gif_base + 1]) {
				case 0xFE:
					terminal_writestring("Comment Extension!");
					for (uint32_t i = 0; i < gif_buffer[gif_base + 2]; i++) {
						terminal_putchar(gif_buffer[gif_base + 3 + i]);
					}
					gif_base += gif_buffer[gif_base + 2];
					terminal_putchar(0x0A);
					terminal_putchar(0x0D);
					break;
				case 0xFF:
					terminal_writestring("Application Extension!");
					for (uint32_t i = 0; i < gif_buffer[gif_base + 2]; i++) {
						terminal_putchar(gif_buffer[gif_base + 3 + i]);
					}
					terminal_putchar(0x0A);
					terminal_putchar(0x0D);
					terminal_writestring("...I Think i'll skip this one.");
					gif_base += gif_buffer[gif_base + 2] + 7;
					write_number(gif_base);
					terminal_putchar(0x0A);
					terminal_putchar(0x0D);
					break;
				case 0xF9:
					terminal_writestring("Graphics Control Extension!");
					terminal_writestring("...I Think i'll skip this one.");
					gif_base += 7;
					break;
				default:
					terminal_writestring("WARNING: i dont know this extension!");
			}
		} else {
			terminal_writestring("Well There is not an extension here.");
			break;
		}
		while (gif_buffer[gif_base] != 0)  {
			gif_base++;
		}
		gif_base++;
		terminal_writestring("Extension parsed!");
	}
	const char* vid_ext_str = "GIF Header Size: ";
	terminal_write(vid_ext_str, strlen(vid_ext_str));
	write_number(gif_base);
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
	terminal_writestring("Now Time to write stuff to the screen!");
	terminal_writestring("I hope nothing goes wrong!");
	while (true) {
		if (gif_buffer[gif_base] == 0x2C) {
			terminal_writestring("Well There is an image desc here.");
			terminal_putchar('X');
			terminal_putchar(':');
			terminal_putchar(' ');
			write_number(gif_buffer[gif_base + 1] + (gif_buffer[gif_base + 2] << 8));
			terminal_putchar(0x0A);
			terminal_putchar(0x0D);
			terminal_putchar('Y');
			terminal_putchar(':');
			terminal_putchar(' ');
			write_number(gif_buffer[gif_base + 3] + (gif_buffer[gif_base + 4] << 8));
			terminal_putchar(0x0A);
			terminal_putchar(0x0D);
			gif_base += 4; // lazy.
			terminal_putchar('H');
			terminal_putchar(':');
			terminal_putchar(' ');
			write_number(gif_buffer[gif_base + 1] + (gif_buffer[gif_base + 2] << 8));
			terminal_putchar(0x0A);
			terminal_putchar(0x0D);
			terminal_putchar('W');
			terminal_putchar(':');
			terminal_putchar(' ');
			write_number(gif_buffer[gif_base + 3] + (gif_buffer[gif_base + 4] << 8));
			terminal_putchar(0x0A);
			terminal_putchar(0x0D);
			gif_base += 5;
		} else {
			terminal_writestring("Well There is not an image desc here.");
			break;
		}
	}
	uint8_t lzw_min_size = gif_buffer[gif_base + 1];
	terminal_writestring("LZW Min Code Size is: ");
	write_number(lzw_min_size);
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
	terminal_writestring("Extra Codes base is: ");
	// ...im using lookup table.
	uint16_t colorCodetable[8];
	colorCodetable[1] = 3;
	colorCodetable[2] = 7;
	colorCodetable[3] = 15;
	colorCodetable[4] = 31;
	colorCodetable[5] = 63;
	colorCodetable[6] = 127;
	colorCodetable[7] = 255;
	uint16_t colorCodeSize = colorCodetable[lzw_min_size - 1];
	write_number(colorCodeSize);
	terminal_putchar(0x0A);
	terminal_putchar(0x0D);
	gif_base++;
	terminal_writestring("The Only Thing left is the image!");
}
