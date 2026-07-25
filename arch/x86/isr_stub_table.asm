%MACRO push_caller_saved 0
	PUSH RAX
	PUSH RCX
	PUSH RDX
	PUSH RDI
	PUSH RSI
	PUSH R8
	PUSH R9
	PUSH R10
	PUSH R11
%ENDMACRO

%MACRO pop_caller_saved 0
	POP R11
	POP R10
	POP R9
	POP R8
	POP RSI
	POP RDI
	POP RDX
	POP RCX
	POP RAX
%ENDMACRO

%MACRO isr_err_stub 1
isr_stub_%+%1:
	push_caller_saved
	CALL exception_handler
	pop_caller_saved
	IRETQ
%ENDMACRO

%MACRO isr_no_err_stub 1
isr_stub_%+%1:
	push_caller_saved
	CALL exception_handler
	pop_caller_saved
	IRETQ
%ENDMACRO

EXTERN exception_handler
EXTERN timer_handler
EXTERN keyboard_handler

isr_no_err_stub 0
isr_no_err_stub 1
isr_no_err_stub 2
isr_no_err_stub 3
isr_no_err_stub 4
isr_no_err_stub 5
isr_no_err_stub 6
isr_no_err_stub 7
isr_err_stub 	8
isr_no_err_stub 9
isr_err_stub 	10
isr_err_stub 	11
isr_err_stub 	12
isr_err_stub 	13
isr_err_stub 	14
isr_no_err_stub 15
isr_no_err_stub 16
isr_err_stub	17
isr_no_err_stub 18
isr_no_err_stub 19
isr_no_err_stub 20
isr_no_err_stub 21
isr_no_err_stub 22
isr_no_err_stub 23
isr_no_err_stub 24
isr_no_err_stub 25
isr_no_err_stub 26
isr_no_err_stub 27
isr_no_err_stub 28
isr_no_err_stub 29
isr_err_stub 	30
isr_no_err_stub 31

GLOBAL isr_stub_32
isr_stub_32:
	push_caller_saved
	CALL timer_handler
	pop_caller_saved
	IRETQ

GLOBAL isr_stub_33
isr_stub_33:
	push_caller_saved
	CALL keyboard_handler
	pop_caller_saved
	IRETQ

GLOBAL isr_stub_table
isr_stub_table:
%ASSIGN i 0
%REP     34
	DQ isr_stub_%+i
	%ASSIGN i i+1
%ENDREP