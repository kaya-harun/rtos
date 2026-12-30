#include "kernel.h"
#include "stm32f401re.h"

#define MAX_TASKS 3

typedef struct TCB
{
	uint32_t *stackPtr;
}TCB;

TCB tasks[MAX_TASKS];
TCB *curTask;
static uint32_t stacks[MAX_TASKS][256] __attribute__((aligned(8)));
uint8_t curTaskI;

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

void KernelInit(void (*taskFunctions[])(void))
{
	SHPR3 |= (0xFU << 20) | (0xEU << 28);		
	InitTasks(taskFunctions);
	Systick_Init();	//Could trigger before SVC
	curTask = tasks;
	__asm volatile("SVC #0x0");
}

void Systick_Handler(void)
{
	Systick_IRQ_Handle();
	ICSR = (0x1U << 28); //Add tick based support
}

void Scheduler()
{
	if(++curTaskI >= MAX_TASKS)
		curTaskI = 0;

	curTask = &tasks[curTaskI];
}
