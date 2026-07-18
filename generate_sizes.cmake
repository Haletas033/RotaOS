file(WRITE "${BIN_DIR}/sizes.inc" "")

# Function to generate sector count include file
function(generate_size_define BIN_FILE DEFINE_NAME)
    file(SIZE "${BIN_FILE}" FILE_SIZE)

    math(EXPR COUNT "(${FILE_SIZE} + 511) / 512")

    file(APPEND "${BIN_DIR}/sizes.inc"
            "%define ${DEFINE_NAME} ${COUNT}\n"
    )

    message(STATUS "${DEFINE_NAME} = ${COUNT}")
endfunction()

generate_size_define("${BIN_DIR}/kernel.bin" KERNEL_SECTORS)
generate_size_define("${BIN_DIR}/loader.bin" LOADER_SECTORS)