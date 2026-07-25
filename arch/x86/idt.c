#include <arch/x86/idt.h>

#include "io.h"
#include "drivers/vga/colors.h"
#include "drivers/vga/vga.h"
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
        outb(PIC1_DATA, 0xFC);
        outb(PIC2_DATA, 0xFF);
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

static struct idtr_t idtr;
void idt_init(void) {
        idtr.limit = sizeof(idt) - 1;
        idtr.base = (uint64_t)&idt[0];

        for (uint8_t vector = 0; vector < 34; ++vector) {
                idt_set_descriptor(vector, isr_stub_table[vector], DEFAULT_ISR_FLAGS);
        }

        __asm__ volatile("LIDT %0" :: "m"(idtr));
        remap_pic();
        __asm__ volatile("STI");
}