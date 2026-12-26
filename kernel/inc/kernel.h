/**
 * \file kernel.h
 * \brief rtos kernel header
 * \date 26.12.2026
 */

#ifndef INC_KERNEL_H_
#define INC_KERNEL_H_

#include <stdint.h>

void KernelInitTasks(void (*taskFunctions[])(void));
void KernelStart(void);

#endif /* INC_KERNERL_H_ */
