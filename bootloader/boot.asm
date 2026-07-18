%include "sizes.inc"

ORG 0x7C00
BITS 16

CLI
XOR AX, AX
MOV DS, AX
MOV ES, AX
MOV SS, AX
MOV SP, 0x7C00
STI

MOV [boot_drive], DL
JMP load_loader

load_loader:
    MOV SI, loader_DAP
    CALL load_sector
    JMP load_kernel

load_kernel:
    MOV SI, kernel_DAP
    CALL load_sector

    ; Jump to the loader for the rest of the bootloader
    JMP 0x07E0:0x0000

load_sector:
	MOV DL, [boot_drive]
	MOV AH, 42H

	MOV CX, [SI + DAP_SECTORS_OFF]

	.load_loop:
		CMP CX, SECTOR_CHUNK_SIZE
		JA .read_full
		JMP .read_partial


	.read_full:
		MOV WORD [SI + DAP_SECTORS_OFF], SECTOR_CHUNK_SIZE
		PUSH SI
		MOV AH, 42H
		INT 13H
		POP SI
        JC disk_error
        ADD WORD [SI + DAP_SEGMENT_OFF], SECTOR_CHUNK_SEGMENTS

        ; Split into 4 words
        ADD WORD [SI + DAP_LBA_OFF], SECTOR_CHUNK_SIZE
        ADC WORD [SI + DAP_LBA_OFF + 2], 0
        ADC WORD [SI + DAP_LBA_OFF + 4], 0
        ADC WORD [SI + DAP_LBA_OFF + 6], 0

        SUB CX, SECTOR_CHUNK_SIZE
        CMP CX, 0
        JNE .load_loop
        RET

    .read_partial:
    		MOV WORD [SI + DAP_SECTORS_OFF], CX
    		PUSH SI
			MOV AH, 42H
			INT 13H
			POP SI
            JC disk_error
            RET


disk_error:
	CALL setup_teletype
	MOV SI, disk_error_msg
	CALL print_msg
	JMP hang

setup_teletype:
	MOV AH, 0EH
	MOV BH, 0
	MOV BL, 7
	RET

print_msg:
	MOV AL, [SI]
	INT 10H
	INC SI
	CMP BYTE [SI], 0
	JNE print_msg
	RET
hang:
	JMP hang

boot_drive: DB 0
disk_error_msg: DB "DISK ERROR", 0

loader_DAP:
    DB 0x10 ; Packet size
    DB 0 ; Reserved
.DAP_sectors:
    DW LOADER_SECTORS ; Sectors to read
    DW 0x0000 ; Offset
.DAP_segment:
    DW 0x7E0 ; Segment
.DAP_start:
    DQ 1 ; Starting LBA

kernel_DAP:
    DB 0x10 ; Packet size
    DB 0 ; Reserved
    DW KERNEL_SECTORS ; Sectors to read
    DW 0x0000 ; Offset
    DW 0x1000 ; Segment
    DQ 1 + LOADER_SECTORS ; Starting LBA

DAP_SECTORS_OFF equ loader_DAP.DAP_sectors - loader_DAP
DAP_SEGMENT_OFF equ loader_DAP.DAP_segment - loader_DAP
DAP_LBA_OFF equ loader_DAP.DAP_start - loader_DAP

SECTOR_CHUNK_SIZE equ 64
SECTOR_CHUNK_SEGMENTS equ SECTOR_CHUNK_SIZE * 32

TIMES 510 - ($ - $$) DB 0
DB 0x55, 0xAA