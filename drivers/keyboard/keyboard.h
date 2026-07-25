#ifndef OSDEV_KEYBOARD_H
#define OSDEV_KEYBOARD_H
#include "stdint.h"

uint8_t number_to_symbol[] = {
    '!',
    '@',
    '#',
    '$',
    '%',
    '^',
    '&',
    '*',
    '(',
    ')'
};

void keyboard_handler(void);

#endif //OSDEV_KEYBOARD_H
