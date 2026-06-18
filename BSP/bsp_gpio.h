#ifndef _BSP_GPIO_H
#define _BSP_GPIO_H

#include "main.h"

/*
		红外控制 PA3
*/
#define LED_PIN 			GPIO_PIN_3
#define LED_PORT	  	GPIOA
#define OpenIR() 			(std_gpio_set_pin(LED_PORT, LED_PIN))
#define CloseIR()			(std_gpio_reset_pin(LED_PORT, LED_PIN))

/*
		CA PA7
*/
#define CO2CA_PIN	    GPIO_PIN_7
#define CO2CA_PORT    GPIOA		
#define CO2CAIO			  (std_gpio_get_input_pin(CO2CA_PORT,CO2CA_PIN))
//#define OpenCA() 			(std_gpio_set_pin(CO2CA_PORT, CO2CA_PIN))
/*
		RT PA5
*/
//#define CO2RT_PIN	    GPIO_PIN_5
//#define CO2RT_PORT    GPIOA		
//#define CO2RTIO			  (std_gpio_get_output_pin(CO2RT_PORT, CO2RT_PIN))

/*
		报警引脚 PA6
*/
#define ALARM_PIN	    GPIO_PIN_6
#define ALARM_PORT  	GPIOA
#define ALARM_SET   	(std_gpio_set_pin(ALARM_PORT, ALARM_PIN))
#define ALARM_CLR	 		(std_gpio_reset_pin(ALARM_PORT, ALARM_PIN))

/*
		调试引脚
*/
#define DBG_PB0_PORT	GPIOB
#define DBG_PB0_PIN		GPIO_PIN_0
#define DBG_PB0_TOGGLE	(std_gpio_toggle_pin(DBG_PB0_PORT, DBG_PB0_PIN))

#define DBG_PB1_PORT	GPIOB
#define DBG_PB1_PIN		GPIO_PIN_1
#define DBG_PB1_TOGGLE	(std_gpio_toggle_pin(DBG_PB1_PORT, DBG_PB1_PIN))

void BSP_GPIO_Init(void);
#endif



