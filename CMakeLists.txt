CMAKE_MINIMUM_REQUIRED(VERSION 3.20)

project(osdev C ASM)

enable_language(ASM)

add_custom_target(os
        COMMAND nasm -f bin
            -i ${CMAKE_BINARY_DIR}/
            ${CMAKE_SOURCE_DIR}/loader.asm
            -o ${CMAKE_BINARY_DIR}/loader.bin

        COMMAND nasm -f elf64
            ${CMAKE_SOURCE_DIR}/kernel.asm
            -o ${CMAKE_BINARY_DIR}/kernel.asm.o

        COMMAND x86_64-linux-gnu-gcc
            -ffreestanding
            -m64
            -mno-red-zone
            -c
            ${CMAKE_SOURCE_DIR}/kernel.c
            -o ${CMAKE_BINARY_DIR}/kernel.o

        COMMAND x86_64-linux-gnu-ld
            -T ${CMAKE_SOURCE_DIR}/linker.ld
            ${CMAKE_BINARY_DIR}/kernel.asm.o
            ${CMAKE_BINARY_DIR}/kernel.o
            -o ${CMAKE_BINARY_DIR}/kernel.elf

        COMMAND objcopy
            -O binary
            ${CMAKE_BINARY_DIR}/kernel.elf
            ${CMAKE_BINARY_DIR}/kernel.bin

        # Make sure sectors and 512 byte aligned
        COMMAND truncate -s %512 ${CMAKE_BINARY_DIR}/loader.bin
        COMMAND truncate -s %512 ${CMAKE_BINARY_DIR}/kernel.bin

        COMMAND ${CMAKE_COMMAND}
            -DBIN_DIR=${CMAKE_BINARY_DIR}
            -P ${CMAKE_SOURCE_DIR}/generate_sizes.cmake

        COMMAND nasm -f bin
            -i ${CMAKE_BINARY_DIR}/
            ${CMAKE_SOURCE_DIR}/boot.asm
            -o ${CMAKE_BINARY_DIR}/boot.bin

        COMMAND cat
            ${CMAKE_BINARY_DIR}/boot.bin
            ${CMAKE_BINARY_DIR}/loader.bin
            ${CMAKE_BINARY_DIR}/kernel.bin
            > ${CMAKE_BINARY_DIR}/os.img

        COMMENT "Building OS image"
)

add_custom_target(run
        COMMAND qemu-system-x86_64
            -drive format=raw,file=${CMAKE_BINARY_DIR}/os.img

        DEPENDS os

        COMMENT "Running OS in QEMU"
)