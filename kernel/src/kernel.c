#include "kernel.h"

#define MAX_TASKS 3

typedef struct TCB
{
	uint32_t *stackPtr;
}TCB;

TCB tasks[MAX_TASKS];
uint8_t curTask;
static uint32_t stacks[MAX_TASKS][256] __attribute__((aligned(8)));
