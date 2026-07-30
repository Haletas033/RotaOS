#ifndef ROTA_VGA_H
#define ROTA_VGA_H

#define VGA_VIDEO_MEMORY ((uint16_t *)0xB8000)

#define VGA_ROW_COUNT 25
#define VGA_ROW_WIDTH 80
#define VGA_SIZE (VGA_ROW_COUNT * VGA_ROW_WIDTH)

#define PACK_CHR_ATTRS(chr, attrs) (((uint8_t)attrs << 8) | (uint8_t)chr)

#define TAB_WIDTH 8

#include <stdint.h>

extern volatile uint16_t *default_video;

void vga_hide_cursor();
void vga_move_cursor(uint16_t pos);
void vga_clear_rows(volatile uint16_t *video, uint16_t start_row, uint16_t end_row,
	uint8_t chr, uint8_t attrs);
void vga_clear_screen(volatile uint16_t *video, uint8_t chr, uint8_t attrs);
void vga_draw_frame(const uint8_t *frame);
void vga_scroll_screen(volatile uint16_t *video, uint8_t rows);
void vga_print_char(volatile uint16_t *video, uint8_t chr, uint8_t attrs);
void vga_print_str(volatile uint16_t *video, const char *msg, uint8_t attrs);

#endif //ROTA_VGA_H
