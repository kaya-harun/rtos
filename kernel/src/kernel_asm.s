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

	@PSP = task0 PSP
	LDR R0, =tasks 	@R0 = &stackPtr
	LDR R0, [R0] 	@R0 = stackPtr		

	@POP callee frame
	LDMIA R0!, {R4-R11}

	MSR PSP, R0

	CPSIE I

	BX LR
