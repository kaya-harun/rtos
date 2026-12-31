#include "kernel.h"
#include "stm32f401re.h"

TCB tasks[MAX_TASKS];
TCB *curTask;
TCB *altCurTask;
static uint32_t stacks[MAX_TASKS][256] __attribute__((aligned(8)));
uint8_t curTaskI;

TCB *readyList;
TCB *blockedList;

static void Insert(TCB **list, TCB* tcb);
static void Remove(TCB **list, TCB* tcb);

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
		Insert(&readyList, &tasks[i]);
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
	if(readyList == NULL)
	{
		curTask = &idleTask;
		return;
	}
	if(curTask->state == BLOCKED)
	{
		curTask = altCurTask;
	}
	curTask = curTask->next;
}

void BlockTask(TCB *tcb)
{
	__asm volatile ("CPSID I");
	if(tcb->state == READY)
	{
		if(tcb == curTask)
		{
			ICSR = (0x1U << 28); //Add tick based support
			altCurTask = curTask->prev;
		}

		Remove(&readyList, tcb);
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
		if(readyList == NULL)
		{
			ICSR = (0x1U << 28); //Add tick based support
			altCurTask = tcb;
		}
		Remove(&blockedList, tcb);
		Insert(&readyList, tcb);
		tcb->state = READY;
	}
	__asm volatile ("CPSIE I");
}

static void Insert(TCB **list, TCB* tcb)
{
	if(*list != NULL)
	{
		tcb->next = (*list)->next;
		(*list)->next->prev = tcb;
		(*list)->next = tcb;
		tcb->prev = (*list);
		(*list) = tcb;
	}
	else
	{
		(*list) = tcb;
		tcb->next = tcb;
		tcb->prev = tcb;
	}
}

static void Remove(TCB **list, TCB* tcb)
{
	if(((*list)->next) == (*list))
		(*list) = NULL;
	else
	{
		tcb->prev->next = tcb->next;
		tcb->next->prev = tcb->prev;
		if(tcb == (*list))
			(*list) = tcb->prev;
	}
}

__attribute ((naked)) void IdleTask(void)
{
	Delay(4000);
	UnblockTask(&tasks[0]);
	UnblockTask(&tasks[1]);
	while(1)
	{
	}
}
