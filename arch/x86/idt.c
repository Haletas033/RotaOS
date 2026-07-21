#include <arch/x86/idt.h>

#include "io.h"
#include "drivers/vga/colors.h"
#include "drivers/vga/vga.h"
#include <arch/x86/scancode.h>
#include <arch/x86/port.h>

__attribute__((aligned(0x10)))
static struct idt_entry_t idt[256];

void remap_pic(void) {
        // Start init
        outb(PIC1_CMD, 0x11);
        outb(PIC2_CMD, 0x11);

        // Vector offset
        outb(PIC1_DATA, 0x20);
        outb(0xA1, 0x28);

        // Cascade
        outb(PIC1_DATA, 0x04);
        outb(PIC2_DATA, 0x02);

        // 8086 mode
        outb(PIC1_DATA, 0x01);
        outb(PIC2_DATA, 0x01);

        // Mask
        outb(PIC1_DATA, 0xFD);
        outb(PIC2_DATA, 0xFF);
}

void keyboard_handler(void) {
        const uint16_t scancode = inb(PS2_DATA);
        if (scancode & 0x80) {
                outb(PIC1_CMD, 0x20);
                return;
        }
        vga_print_char(default_video, scancodes[scancode], VGA_DEFAULT_COLOR);
        outb(0x20, 0x20);
}

void exception_handler(void) {
        vga_print_str(default_video, "EXCEPTION!!!", VGA_DEFAULT_COLOR);
        __asm__ volatile("CLI; HLT");
}

void idt_set_descriptor(const uint8_t vector, void *isr, const uint8_t flags) {
        struct idt_entry_t *descriptor = &idt[vector];

        descriptor->low_isr = (uint64_t)isr & 0xFFFF;
        descriptor->kernel_cs = 0x08;
        descriptor->ist = 0;
        descriptor->attributes = flags;
        descriptor->mid_isr = ((uint64_t)isr >> 16) & 0xFFFF;
        descriptor->high_isr = ((uint64_t)isr >> 32) & 0xFFFFFFFF;
        descriptor->reserved = 0;
}

extern void *isr_stub_table[];
extern void isr_stub_33(void);

static struct idtr_t idtr;
void idt_init(void) {
        idtr.limit = sizeof(idt) - 1;
        idtr.base = (uint64_t)&idt[0];

        for (uint8_t vector = 0; vector < 32; ++vector) {
                idt_set_descriptor(vector, isr_stub_table[vector], 0b10001110);
        }

        idt_set_descriptor(33, isr_stub_33, 0b10001110);

        __asm__ volatile("LIDT %0" :: "m"(idtr));
        remap_pic();
        __asm__ volatile("STI");
}