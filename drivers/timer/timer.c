#include "timer.h"

#include "arch/x86/io.h"
#include "arch/x86/port.h"

uint64_t tick = 0;

void set_PIT_rate(const uint16_t hertz) {
    const uint16_t divisor = (uint16_t)(DEFAULT_PIT_RATE/hertz);
    outb(0x43, 0b00110110);
    outb(0x40, (uint8_t)(divisor & 0xFF));
    outb(0x40, (uint8_t)((divisor >> 8) & 0xFF));
}

void timer_handler(void) {
    ++tick;
    outb(PIC1_CMD, 0x20);
}
