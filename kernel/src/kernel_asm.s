.syntax unified
.cpu cortex-m4
.thumb
.text

.extern curTask
.extern tasks 

.global SVCall_Handler

.thumb_func
SVCall_Handler:
	CPSID I

	@curTask = 0	
	LDR R0, =curTask @R0 = &curTask
	MOV R1, #0x0
	STR R1, [R0] @*curTask = 0x0

	@PSP = task0 PSP
	LDR R0, =tasks 	@R0 = &stackPtr
	LDR R0, [R0] 	@R0 = stackPtr		

	@POP callee frame
	LDMIA R0!, {R4-R11}

	MSR PSP, R0

	CPSIE I

	BX LR
