#include "queue.h"

void Enqueue(Queue *queue, TCB *tcb)
{
	if((queue->front != NULL) && (queue->rear != NULL))
	{
		queue->rear->prev = tcb;
		tcb->next = queue->rear;
		tcb->prev = NULL;
		queue->rear = tcb;
	}
	else
	{
		queue->front = tcb;
		queue->rear = tcb;
		tcb->prev = NULL;
		tcb->next = NULL;
	}
}

void Dequeue(Queue *queue)
{
	if((queue->front != NULL) && (queue->rear != NULL))
	{
		if(queue->front->prev != NULL)
		{
			queue->front = queue->front->prev;
			queue->front->next = NULL;
		}
		else
		{
			queue->front = NULL;
			queue->rear = NULL;
		}
	}
}

void RemoveQ(Queue *queue, TCB *tcb)
{
	if(tcb->prev != NULL)
		tcb->prev->next = tcb->next;
	else
		queue->rear = tcb->next;

	if(tcb->next != NULL)
		tcb->next->prev = tcb->prev;
	else
		queue->front = tcb->prev;
}
