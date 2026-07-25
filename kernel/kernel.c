#include <stdint.h>
#include <drivers/vga/colors.h>
#include <drivers/vga/vga.h>

#include <arch/x86/idt.h>

#include "drivers/speaker/speaker.h"
#include "drivers/timer/timer.h"

void start_kernel(void) {
	idt_init();
	set_PIT_rate(1000);
	set_speaker_hertz(440);

	vga_clear_screen(default_video, ' ', VGA_DEFAULT_COLOR);

	// Print color set
	for (uint8_t i = 0; i < 16; ++i) {
		vga_print_char(default_video, 0xDB, i & 0x0F);
	}

	vga_print_char(default_video, '\n', 0x00);

	vga_print_str(default_video, "Welcome to Rota OS v0.0.1\n\n", VGA_DEFAULT_COLOR);

	vga_print_str(default_video, "character set: \n", VGA_DEFAULT_COLOR);

	// Print character set
	for (uint16_t i = 0x01; i <= 0xFF; ++i) {
		if (i % 16 == 0) {
			vga_print_char(default_video, '\n', 0x00);
		}
		vga_print_char(default_video, i, VGA_DEFAULT_COLOR);
	}

	while (1) {
		__asm("HLT");
	}
}
