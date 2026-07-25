#ifndef OSDEV_TIMER_H
#define OSDEV_TIMER_H
#include <stdint.h>

#define DEFAULT_PIT_RATE 1193180

extern uint64_t tick;

void set_PIT_rate(uint16_t hertz);
void timer_handler(void);

#endif //OSDEV_TIMER_H
