cmake_minimum_required(VERSION 3.20)

project(rota C ASM)

# ====================[TOOLS]====================
find_program(NASM nasm REQUIRED)
find_program(OBJCOPY objcopy REQUIRED)
find_program(TRUNCATE truncate REQUIRED)
find_program(CAT cat REQUIRED)
find_program(QEMU qemu-system-x86_64 REQUIRED)

set(CROSS_PREFIX x86_64-linux-gnu)

find_program(CROSS_LD  ${CROSS_PREFIX}-ld REQUIRED)

# ====================[DIRS]====================
set(BOOT_DIR   ${CMAKE_SOURCE_DIR}/bootloader)
set(KERNEL_DIR ${CMAKE_SOURCE_DIR}/kernel)
set(LIB_DIR ${CMAKE_SOURCE_DIR}/lib)
set(CONFIG_DIR ${CMAKE_SOURCE_DIR}/config)
set(ARCH_x86_DIR ${CMAKE_SOURCE_DIR}/arch/x86)

set(BIN_DIR ${CMAKE_BINARY_DIR})

# ================[OUTPUT FILES]================
set(BOOT_BIN        ${BIN_DIR}/boot.bin)
set(LOADER_BIN      ${BIN_DIR}/loader.bin)
set(KERNEL_BIN      ${BIN_DIR}/kernel.bin)
set(KERNEL_ELF      ${BIN_DIR}/kernel.elf)
set(KERNEL_ASM_OBJ  ${BIN_DIR}/kernel.asm.o)
set(ISR_ASM_OBJ     ${BIN_DIR}/isr.asm.o)
set(SIZES_INC       ${BIN_DIR}/sizes.inc)
set(OS_IMAGE        ${BIN_DIR}/rota.img)

# Build loader binary
add_custom_command(
        OUTPUT ${LOADER_BIN}
        COMMAND ${NASM} -f bin
            -i ${BIN_DIR}/
            ${BOOT_DIR}/loader.asm
            -o ${LOADER_BIN}

        # Make sure sectors and 512 byte aligned
        COMMAND ${TRUNCATE} -s %512 ${LOADER_BIN}

        DEPENDS ${BOOT_DIR}/loader.asm

        COMMENT "Building loader binary..."
)

# Build isr assembly object
add_custom_command(
        OUTPUT ${ISR_ASM_OBJ}
        COMMAND ${NASM} -f elf64
        ${ARCH_x86_DIR}/isr_stub_table.asm
        -o ${ISR_ASM_OBJ}

        DEPENDS ${ARCH_x86_DIR}/isr_stub_table.asm

        COMMENT "Building isr assembly object..."
)

# Build kernel assembly object
add_custom_command(
        OUTPUT ${KERNEL_ASM_OBJ}
        COMMAND ${NASM} -f elf64
            ${BOOT_DIR}/kernel.asm
            -o ${KERNEL_ASM_OBJ}

        DEPENDS ${BOOT_DIR}/kernel.asm

        COMMENT "Building kernel assembly object..."
)

# Build kernel object
add_library(kernel_c STATIC
        ${CMAKE_SOURCE_DIR}/kernel/kernel.c
        ${CMAKE_SOURCE_DIR}/drivers/vga/colors.h
        ${CMAKE_SOURCE_DIR}/drivers/vga/vga.c
        ${CMAKE_SOURCE_DIR}/drivers/vga/vga.h
        ${CMAKE_SOURCE_DIR}/arch/x86/io.h
        ${CMAKE_SOURCE_DIR}/arch/x86/idt.h
        ${CMAKE_SOURCE_DIR}/arch/x86/idt.c
        ${CMAKE_SOURCE_DIR}/arch/x86/scancode.h
        ${CMAKE_SOURCE_DIR}/arch/x86/port.h
        drivers/keyboard/keyboard.h
        drivers/keyboard/keyboard.c
        drivers/timer/timer.h
        drivers/timer/timer.c
        drivers/speaker/speaker.h
        drivers/speaker/speaker.c
)


target_include_directories(kernel_c PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${LIB_DIR}
)

target_compile_options(kernel_c PRIVATE
        -ffreestanding
        -nostdinc
        -m64
        -mgeneral-regs-only
        -mno-red-zone
)

# Build kernel ELF
add_custom_command(
        OUTPUT ${KERNEL_ELF}
        COMMAND ${CROSS_LD}
            -T ${CONFIG_DIR}/linker.ld
            ${KERNEL_ASM_OBJ}
            ${ISR_ASM_OBJ}
            $<TARGET_FILE:kernel_c>
            -o ${KERNEL_ELF}

        DEPENDS
            ${CONFIG_DIR}/linker.ld
            ${KERNEL_ASM_OBJ}
            ${ISR_ASM_OBJ}
            $<TARGET_FILE:kernel_c>

        COMMENT "Building kernel ELF..."
)

# Build kernel binary
add_custom_command(
        OUTPUT ${KERNEL_BIN}
        COMMAND ${OBJCOPY}
            -O binary
            ${KERNEL_ELF}
            ${KERNEL_BIN}

        # Make sure sectors and 512 byte aligned
        COMMAND ${TRUNCATE} -s %512 ${KERNEL_BIN}

        DEPENDS ${KERNEL_ELF}

        COMMENT "Building kernel binary..."
)

# Generate sector sizes
add_custom_command(
        OUTPUT ${SIZES_INC}
        COMMAND ${CMAKE_COMMAND}
            -DBIN_DIR=${BIN_DIR}
            -P ${CONFIG_DIR}/generate_sizes.cmake

        DEPENDS
            ${LOADER_BIN}
            ${KERNEL_BIN}

        COMMENT "Generating sector sizes..."
)

# Build boot binary
add_custom_command(
        OUTPUT ${BOOT_BIN}
        COMMAND ${NASM} -f bin
            -i ${BIN_DIR}/
            ${BOOT_DIR}/boot.asm
            -o ${BOOT_BIN}

        DEPENDS
            ${BOOT_DIR}/boot.asm
            ${SIZES_INC}

        COMMENT "Building boot binary..."
)

# Build OS image
add_custom_command(
        OUTPUT ${OS_IMAGE}
        COMMAND ${CAT}
            ${BOOT_BIN}
            ${LOADER_BIN}
            ${KERNEL_BIN}
            > ${OS_IMAGE}

        DEPENDS
            ${LOADER_BIN}
            ${KERNEL_BIN}
            ${BOOT_BIN}

        COMMENT "Building OS image..."
)

add_custom_target(os
    DEPENDS ${OS_IMAGE}
)

add_custom_target(run
    COMMAND ${QEMU}
        -drive format=raw,file=${OS_IMAGE}
        -audiodev sdl,id=speaker
        -machine pcspk-audiodev=speaker

        DEPENDS os

        COMMENT "Running OS in QEMU"
)