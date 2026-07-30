#include "vga.h"

#include <stdint.h>
#include <drivers/vga/colors.h>
#include <arch/x86/io.h>

#include "drivers/speaker/speaker.h"
#include "drivers/timer/timer.h"

volatile uint16_t *default_video = VGA_VIDEO_MEMORY;

static uint16_t vga_cursor_pos = 0;

void vga_hide_cursor() {
	outb(0x3D4, 0x0A);
	const uint8_t cursor = inb(0x3D5);
	outb(0x3D5, cursor | 0x20);
}

void vga_move_cursor(const uint16_t pos) {
	outb(0x3D4, 0x0F);
	outb(0x3D5, pos & 0xFF);

	outb(0x3D4, 0x0E);
	outb(0x3D5, (pos >> 8) & 0xFF);
}

void vga_clear_rows(volatile uint16_t *video, const uint16_t start_row, const uint16_t end_row,
	const uint8_t chr, const uint8_t attrs)
{
	const uint16_t start = start_row * VGA_ROW_WIDTH;
	const uint16_t end = end_row * VGA_ROW_WIDTH;
	for (uint16_t i = start; i < end; ++i) {
		video[i] = PACK_CHR_ATTRS(chr, attrs);
	}
}

void vga_clear_screen(volatile uint16_t *video, const uint8_t chr, const uint8_t attrs) {
	vga_clear_rows(video, 0, VGA_ROW_COUNT, chr, attrs);
	vga_cursor_pos = 0;
	vga_move_cursor(0);
}

void vga_draw_frame(const uint8_t *frame) {
	for (int i = 0; i < 2000; i++) {
		VGA_VIDEO_MEMORY[i] = (0x0F << 8) | frame[i];
	}
}

void vga_scroll_screen(volatile uint16_t *video, const uint8_t rows) {
	const uint16_t row_count = VGA_ROW_COUNT - rows;
	const uint16_t row_size = row_count * VGA_ROW_WIDTH;
	const uint16_t offset = rows * VGA_ROW_WIDTH;
	for (uint16_t i = 0; i < row_size; ++i) {
		video[i] = video[i + offset];
	}

	// Clear new space
	vga_clear_rows(video, row_count, VGA_ROW_COUNT, ' ', VGA_DEFAULT_COLOR);

	if (vga_cursor_pos >= offset) {
		vga_cursor_pos -= offset;
	}
	else {
		vga_cursor_pos = 0;
	}
	vga_move_cursor(vga_cursor_pos);
}

void vga_print_char(volatile uint16_t *video, const uint8_t chr, const uint8_t attrs) {
	if (chr == '\n') {
		vga_cursor_pos += VGA_ROW_WIDTH - (vga_cursor_pos % VGA_ROW_WIDTH);
	} else if (chr == '\t') {
		vga_cursor_pos += TAB_WIDTH;
	} else if (chr == '\r') {
		vga_cursor_pos -= vga_cursor_pos % VGA_ROW_WIDTH;
	} else if (chr == '\b') {
		--vga_cursor_pos;
		video[vga_cursor_pos] = ' ';
	} else if (chr == '\a') {
		start_speaker();
		const uint64_t start_tick = tick;
		while (tick - start_tick < 150) {}
		stop_speaker();
		++vga_cursor_pos;

	} else {
		video[vga_cursor_pos++] = PACK_CHR_ATTRS(chr, attrs);;
	}

	if (vga_cursor_pos >= VGA_SIZE) {
		vga_scroll_screen(video, 1);
	}

	vga_move_cursor(vga_cursor_pos);
}

void vga_print_str(volatile uint16_t *video, const char *msg, const uint8_t attrs) {
	int32_t str_i = 0;
	while (msg[str_i] != '\0') {
		vga_print_char(video, msg[str_i++], attrs);
	}
}
