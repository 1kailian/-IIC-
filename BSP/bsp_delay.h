#ifndef _BSP_DELAY_H
#define _BSP_DELAY_H


#include "main.h"

#define IWDG_CLR() 	     IWDG->CR = IWDG_RELOAD     //??

void SysTick_Init(void);
void delay_ms(uint16_t ms);
void delay_us(uint16_t us);

void IWDG_Init(void);

#endif

