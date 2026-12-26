#include "kernel.h"

#define MAX_TASKS 3

typedef struct TCB
{
	uint32_t *stackPtr;
}TCB;

TCB tasks[MAX_TASKS];
uint8_t curTask;
static uint32_t stacks[MAX_TASKS][256] __attribute__((aligned(8)));

static void InitTasks(void (*taskFunctions[])(void))
{
	for(int i = 0; i < MAX_TASKS; i++)
	{
		tasks[i].stackPtr = stacks[i] + 256;

		*(--(tasks[i].stackPtr)) = 0x1000000; //PSR
		*(--(tasks[i].stackPtr)) = (uint32_t)taskFunctions[i]; //Return address
		*(--(tasks[i].stackPtr)) = 0x0; //LR
		tasks[i].stackPtr -= 5; //R12, R3-R0
		tasks[i].stackPtr -= 8; //R4-R11
	}
}

void KernelInitTasks(void (*taskFunctions[])(void))
{
	InitTasks(taskFunctions);
}

void KernelStart(void)
{
	__asm volatile("SVC #0x0");
}
