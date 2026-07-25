#include "speaker.h"

#include "arch/x86/io.h"


void set_speaker_hertz(const uint16_t hertz) {
    const uint16_t divisor = (uint16_t)(DEFAULT_SPEAKER_HERTZ/hertz);
    outb(0x43, 0b10110110);
    outb(0x42, (uint8_t)(divisor & 0xFF));
    outb(0x42, (uint8_t)((divisor >> 8) & 0xFF));
}
void start_speaker() {
    outb(0x61, inb(0x61) | 3);
}
void stop_speaker() {
    outb(0x61, inb(0x61) & 0xFC);
}