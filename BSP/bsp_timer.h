#ifndef _BSP_TIMER_H
#define _BSP_TIMER_H

#include "main.h"

#define TIM1_CH_PORT  GPIOA
#define TIM1_CH_PIN   GPIO_PIN_0 
#define TIM1_CH_CHL   TIM_CHANNEL_1

#define TIM_PER	  		(24000 - 1)
#define TIM_ARR	  		(1000 - 1)



void APP_TimPwmConfig(void);
void TIM_Init(void);
void PWM_Set_CCR(uint16_t value);
void TIM_CH_GPIO_Init(void);

#endif

