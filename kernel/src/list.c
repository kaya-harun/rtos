#include "list.h"

void Insert(TCB **list, TCB* tcb)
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

void Remove(TCB **list, TCB* tcb)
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

