.syntax unified
.cpu cortex-m4
.thumb
.text

.extern curTask
.extern tasks 
.extern Scheduler

.global SVCall_Handler
.global PendSV_Handler

.thumb_func
SVCall_Handler:
	CPSID I

	@PSP = task0 PSP use current task
	LDR R0, =tasks 	@R0 = &stackPtr
	LDR R0, [R0] 	@R0 = stackPtr		

	@POP callee frame
	LDMIA R0!, {R4-R11}

	MSR PSP, R0

	CPSIE I

	BX LR

.thumb_func
PendSV_Handler:
	CPSID I
	@Save callee frame of curTask
	MRS R0, PSP
	STMDB R0!, {R4-R11}

	@Save PSP of curTask
	LDR R1, =curTask @R1 = &curTask	
	LDR R2, [R1] @R2 = *curTask / &stackPtr
	STR R0, [R2]

	PUSH {R3, LR} @Double-Word stack aglinment
	BL Scheduler
	POP {R3, LR}

	@Get PSP of curTask
	LDR R1, =curTask @R1 = &curTask	
	LDR R2, [R1] @R2 = *curTask / &stackPtr
	LDR R0, [R2]

	@POP calle of curTask
	LDMIA R0!, {R4-R11}
	MSR PSP, R0

	CPSIE I

	BX LR
