[BITS 64]

global _start

_start:
	MOV RSP, 0x90000

	EXTERN start_kernel
	CALL start_kernel
	
