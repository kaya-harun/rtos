#ifndef INC_QUEUE_H_
#define INC_QUEUE_H_

#include "kernel.h"

typedef struct Queue
{
	TCB *front;
	TCB *rear;	
}Queue;

void Enqueue(Queue *queue, TCB *tcb);
void Dequeue(Queue *queue);
void RemoveQ(Queue *queue, TCB *tcb);
#endif /* INC_QUEUE_H_ */
