#include <stdint.h>
#include <drivers/vga/colors.h>
#include <drivers/vga/vga.h>

void start_kernel(void) {
	volatile uint16_t *video = VGA_VIDEO_MEMORY;
	vga_clear_screen(video, ' ', VGA_DEFAULT_COLOR);

	for (uint8_t i = 0; i < 16; ++i) {
		vga_print_char(video, 0xDB, i & 0x0F);
	}

	vga_print_char(video, '\n', 0x00);

	vga_print_str(video, "Welcome to Rota OS v0.0.1\n\n", VGA_DEFAULT_COLOR);

	vga_print_str(video, "character set: \n", VGA_DEFAULT_COLOR);

	for (uint16_t i = 0x01; i <= 0xFF; ++i) {
		if (i % 16 == 0) {
			vga_print_char(video, '\n', 0x00);
		}
		vga_print_char(video, i, VGA_DEFAULT_COLOR);
	}

	while (1) {
		__asm("HLT");
	}
}
