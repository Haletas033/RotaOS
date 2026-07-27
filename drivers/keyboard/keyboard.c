#include "keyboard.h"

#include "arch/x86/io.h"
#include "arch/x86/port.h"
#include "drivers/vga/colors.h"
#include "drivers/vga/vga.h"
#include "arch/x86/scancode.h"

static uint8_t shift_down;
static uint8_t caps_down;

void keyboard_handler(void) {
    uint8_t released = false;
    const uint16_t scancode = inb(PS2_DATA);
    if (scancode & 0x80) {
        released = true;
    }

    if (scancode == L_SHIFT || scancode == (L_SHIFT | 0x80)) {
        shift_down = !released;
        outb(PIC1_CMD, 0x20);
        return;
    }

    if (scancode == CAPS_LOCK) {
        caps_down = !caps_down;
        outb(PIC1_CMD, 0x20);
        return;
    }

    if (released) {
        outb(PIC1_CMD, 0x20);
        return;
    }

    uint8_t chr = scancodes[scancode];
    if (chr >= 'a' && chr <= 'z' && (shift_down ^ caps_down)) {
        chr &= ~32;
    }

    if (chr >= '0' && chr <= '9' && (shift_down ^ caps_down)) {
        chr = number_to_symbol[chr - '0' - 1];
    }
    vga_print_char(default_video, chr, VGA_DEFAULT_COLOR);
    outb(PIC1_CMD, 0x20);
}
