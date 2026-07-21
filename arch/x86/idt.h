#ifndef OSDEV_IDT_H
#define OSDEV_IDT_H

#include <stdint.h>

struct idt_entry_t {
        uint16_t low_isr;
        uint16_t kernel_cs;
        uint8_t ist;
        uint8_t attributes;
        uint16_t mid_isr;
        uint32_t high_isr;
        uint32_t reserved;
} __attribute__((packed));

struct idtr_t {
        uint16_t limit;
        uint64_t base;
} __attribute__((packed));

void idt_init(void);

#endif //OSDEV_IDT_H
