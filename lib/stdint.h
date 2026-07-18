#ifndef OSDEV_STDINT_H
#define OSDEV_STDINT_H

// SIGNED
typedef char int8_t;
static_assert(sizeof(int8_t) == 1, "Wrong char assumption");

typedef short int16_t;
static_assert(sizeof(int16_t) == 2, "Wrong short assumption");

typedef int int32_t;
static_assert(sizeof(int32_t) == 4, "Wrong int assumption");

typedef long long int64_t;
static_assert(sizeof(int64_t) == 8, "Wrong long long assumption");


// UNSIGNED
typedef unsigned char uint8_t;
static_assert(sizeof(uint8_t) == 1, "Wrong char assumption");

typedef unsigned short uint16_t;
static_assert(sizeof(uint16_t) == 2, "Wrong short assumption");

typedef unsigned int uint32_t;
static_assert(sizeof(uint32_t) == 4, "Wrong int assumption");

typedef unsigned long long uint64_t;
static_assert(sizeof(uint64_t) == 8, "Wrong long long assumption");

#endif //OSDEV_STDINT_H
