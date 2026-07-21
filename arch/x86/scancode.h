#ifndef OSDEV_SCANCODE_H
#define OSDEV_SCANCODE_H
#include <stdint.h>

uint16_t scancodes[] = {
        0 /* Error */,
        27 /* ESC */,
        '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b', '\t',
        'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
        0 /* L Ctrl */,
        'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
        0 /* L Shift */,
        '\\', 'z', 'x', 'c', 'v','b', 'n', 'm', ',', '.', '/',
        0 /* R Shift */,
        0 /* Keypad-* */,
        0 /* L Alt */,
        ' '

};

#endif //OSDEV_SCANCODE_H
