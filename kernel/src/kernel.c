#include "kernel.h"
#include "stm32f401re.h"
#include "list.h"
#include "queue.h"

TCB tasks[MAX_TASKS];
TCB *curTask;
static uint32_t stacks[MAX_TASKS][256] __attribute__((aligned(8)));

Queue readyQueue;
TCB *readyList;
TCB *blockedList;

__attribute ((naked)) void IdleTask(void);
TCB idleTask;
static uint32_t idleStack[1][256] __attribute__((aligned(8)));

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

		tasks[i].state = READY;
		Enqueue(&readyQueue, &tasks[i]);
	}

	//Init idle task

	idleTask.stackPtr = idleStack[0] + 256;

	*(--(idleTask.stackPtr)) = 0x1000000; //PSR
	*(--(idleTask.stackPtr)) = (uint32_t)IdleTask; //Return address
	*(--(idleTask.stackPtr)) = 0x0; //LR
	idleTask.stackPtr -= 5; //R12, R3-R0
	idleTask.stackPtr -= 8; //R4-R11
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
	if((readyQueue.front == NULL) && (readyQueue.rear == NULL))
	{
		curTask = &idleTask;
	}
	else
	{
		if(curTask->state != BLOCKED)
		{
			Dequeue(&readyQueue);
			Enqueue(&readyQueue, curTask);
		}
		curTask = readyQueue.front;
			
	}
}

void BlockTask(TCB *tcb)
{
	__asm volatile ("CPSID I");
	if(tcb->state == READY)
	{
		if(tcb == curTask)
		{
			ICSR = (0x1U << 28); //Add tick based support
		}

		RemoveQ(&readyQueue, tcb);
		Insert(&blockedList, tcb);
		tcb->state = BLOCKED;
	}
	__asm volatile ("CPSIE I");
}

void UnblockTask(TCB *tcb)
{
	__asm volatile ("CPSID I");
	if(tcb->state == BLOCKED)
	{
		if((readyQueue.front == NULL) && (readyQueue.rear == NULL))
		{
			ICSR = (0x1U << 28); //Add tick based support
		}

		Remove(&blockedList, tcb);
		Enqueue(&readyQueue, tcb);
		tcb->state = READY;
	}
	__asm volatile ("CPSIE I");
}


__attribute ((weak)) void IdleTask(void)
{
	while(1);
}
