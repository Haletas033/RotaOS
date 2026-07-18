ORG 0x7E00
[BITS 16]

_start:
    CALL check_A20
    CMP AX, 1
    JE protected_mode
    JMP enable_A20

check_A20:
; Returns 0 in AX if A20 is disabled otherwise 1
	PUSHF
	PUSH DS
	PUSH ES
	PUSH DI
	PUSH SI

	CLI

	XOR AX, AX
	MOV ES, AX

	NOT AX
	MOV DS, AX

	MOV DI, 0x0500
	MOV SI, 0x0510

	XOR AX, AX
	MOV AL, BYTE [ES:DI]
	PUSH AX

	XOR AX, AX
	MOV AL, BYTE [DS:SI]
	PUSH AX

	MOV BYTE [ES:DI], 0x00
	MOV BYTE [DS:SI], 0xFF

	CMP BYTE [ES:DI], 0xFF

	POP AX
	MOV BYTE [DS:SI], AL

	POP AX
	MOV BYTE [ES:DI], AL

	MOV AX, 0
	JE check_A20__exit
	MOV AX, 1

check_A20__exit:
	POP SI
	POP DI
	POP ES
	POP DS
	POPF
	RET

enable_A20:
	MOV AX, 0x2401
	INT 0x15

	; Check for errors
	JC A20_error
	CMP AH, 0
	JNE A20_error

	; Check if enabled
	CALL check_A20
	CMP AX, 0
	JE A20_error
	JMP protected_mode

A20_error:
	CALL setup_teletype
	MOV SI, A20_error_msg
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

protected_mode:
	CALL setGDT

	CLI ; Disable interrupts

	; Switch to Protected Mode
	MOV EAX, CR0
	OR EAX, 0x1
	MOV CR0, EAX

	JMP codeseg:start_protected_mode

GDTR:
	DW 0 ; Limit storage
	DD 0 ; Base storage

setGDT:
	XOR EAX, EAX
	MOV AX, DS
	SHL EAX, 4
	ADD EAX, GDT
	MOV [GDTR + 2], EAX
	MOV EAX, GDT_end
	SUB EAX, GDT
	DEC EAX
	MOV [GDTR], AX
	LGDT [GDTR]
	RET

[BITS 32]
start_protected_mode:
	MOV AX, dataseg
	MOV DS, AX
	MOV ES, AX
	MOV FS, AX
	MOV GS, AX
	MOV SS, AX
	MOV ESP, 0x90000

clear_page_tables:
	PML4T_ADDR equ 0x1000
	PAGE_TABLE_SIZE equ 4096

	MOV EDI, PML4T_ADDR
	MOV CR3, EDI

	XOR EAX, EAX
	MOV ECX, PAGE_TABLE_SIZE
	REP stosd ; Write enough space for the 4 page tables

	MOV EDI, CR3 ; Reset to the beginning for the page table

link_page_tables:
	PML4T_ADDR equ 0x1000
	PDPT_ADDR equ 0x2000
	PDT_ADDR equ 0x3000
	PT_ADDR equ 0x4000

	PT_ADDR_MASK equ 0xFFFFFFFFFF000
	PT_PRESENT equ 1 ; Marks the entry in use
	PT_READABLE equ 2 ; Marks the entry as r/w

	; EDI is currently set to PML4T_ADDR
	MOV DWORD [EDI], PDPT_ADDR & PT_ADDR_MASK | PT_PRESENT | PT_READABLE

	MOV EDI, PDPT_ADDR
	MOV DWORD [EDI], PDT_ADDR & PT_ADDR_MASK | PT_PRESENT | PT_READABLE

	MOV EDI, PDT_ADDR
	MOV DWORD [EDI], PT_ADDR & PT_ADDR_MASK | PT_PRESENT | PT_READABLE

fill_page_tables:
	ENTRIES_PER_PT equ 512
	PT_ENTRY_SIZE equ 8
	PAGE_SIZE equ 0x1000

	MOV EDI, PT_ADDR
	MOV EBX, PT_PRESENT | PT_READABLE
	MOV ECX, ENTRIES_PER_PT

	.SetEntry:
		MOV DWORD [EDI], EBX
		ADD EBX, PAGE_SIZE
		ADD EDI, PT_ENTRY_SIZE
		LOOP .SetEntry

enable_PAE:
	CR4_PAE_ENABLE equ 1 << 5
	MOV EAX, CR4
	OR EAX, CR4_PAE_ENABLE
	MOV CR4, EAX

enable_long_mode:
	EFER_MSR equ 0xC0000080
	EFER_LM_ENABLE equ 1 << 8

	MOV ECX, EFER_MSR
	RDMSR
	OR EAX, EFER_LM_ENABLE
	WRMSR

enable_paging:
	CR0_PG_ENABLE equ 1 << 31
	MOV EAX, CR0
	OR EAX, CR0_PG_ENABLE
	MOV CR0, EAX


enter_long_mode:
	mov dword [0xB8000], 0x1F581F58 ; "XX"
	LGDT [GDT64.Pointer]
	JMP GDT64.Code:0x10000

GDT64:
	; Access bits
	PRESENT  equ 1 << 7
	NOT_SYS  equ 1 << 4
	EXEC     equ 1 << 3
	DC       equ 1 << 2
	RW       equ 1 << 1
	ACCESSED equ 1 << 0

	; Flag bits
	GRAN_4K   equ 1 << 7
	SZ_32     equ 1 << 6
	LONG_MODE equ 1 << 5

	.Null: equ $ - GDT64
		dq 0
	.Code equ $ - GDT64
		.Code.limit_lo: dw 0xFFFF
		.Code.base_lo: dw 0
		.Code.base_mid: db 0
		.Code.access: db PRESENT | NOT_SYS | EXEC | RW
		.Code.flags: db GRAN_4K | LONG_MODE | 0xF ; Flags & Limit
		.Code.base_hi: db 0
	.Data: equ $ - GDT64
		.Data.limit_lo: dw 0xFFFF
		.Data.base_lo: dw 0
		.Data.base_mid: db 0
		.Data.access: db PRESENT | NOT_SYS | RW
		.Data.Flags: db GRAN_4K | SZ_32 | 0xF ; Flags & Limit
		.Data.base_hi: db 0
	.Pointer:
		dw $ - GDT64 - 1
		dq GDT64

GDT:
	DQ 0 ; Null Descriptor

GDT_code:
	; Code Segment Descriptor
	DW 0xFFFF    ; Limit
	DW 0x0000    ; Base
	DB 0x00      ; Base
	DB 10011010b ; Access byte
	DB 11001111b ; Flags
	DB 0x00      ; Base

GDT_data:
	; Data Segment Descriptor
	DW 0xFFFF    ; Limit
	DW 0x0000    ; Base
	DB 0x00      ; Base
	DB 10010010b ; Access byte
	DB 11001111b ; Flags
	DB 0x00      ; Base
GDT_end:

A20_error_msg: DB "A20 ERROR", 0

codeseg equ GDT_code - GDT
dataseg equ GDT_data - GDT

codeseg64 equ GDT64.Code - GDT64
dataseg64 equ GDT64.Data - GDT64