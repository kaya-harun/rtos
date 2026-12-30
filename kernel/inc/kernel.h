/**
 * \file kernel.h
 * \brief rtos kernel header
 * \date 26.12.2026
 */

#ifndef INC_KERNEL_H_
#define INC_KERNEL_H_

#include <stdint.h>
#include <stddef.h>

#define MAX_TASKS 3

typedef enum
{
	BLOCKED,
	READY	
}TaskState;

typedef struct TCB TCB;

struct TCB
{
	uint32_t *stackPtr;
	TCB *next;
	TCB *prev;
	TaskState state;
};

extern TCB tasks[MAX_TASKS];

#define SHPR3	(*((volatile uint32_t*)0xE000ED20))
#define ICSR	(*((volatile uint32_t*)0xE000ED04))

void KernelInit(void (*taskFunctions[])(void));
void BlockTask(TCB *tcb);
void UnblockTask(TCB *tcb);

#endif /* INC_KERNERL_H_ */
