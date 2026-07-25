#ifndef ROTA_IDT_H
#define ROTA_IDT_H

#define PACK_ISR_FLAGS(PRESENT, MODE, GATE) (PRESENT) << 7 | (PRESENT) << 5 | 0 << 4 | (GATE)
#define DEFAULT_ISR_FLAGS PACK_ISR_FLAGS(1, 0, 14)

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

#endif //ROTA_IDT_H
