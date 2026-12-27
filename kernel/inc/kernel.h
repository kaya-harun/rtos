/**
 * \file kernel.h
 * \brief rtos kernel header
 * \date 26.12.2026
 */

#ifndef INC_KERNEL_H_
#define INC_KERNEL_H_

#include <stdint.h>


#define SHPR3	(*((volatile uint32_t*)0xE000ED20))
#define ICSR	(*((volatile uint32_t*)0xE000ED04))

void KernelInit(void (*taskFunctions[])(void));

#endif /* INC_KERNERL_H_ */
