#ifndef ADC_H
#define ADC_H

#include "main.h"


#define LED_ADC_PIN 			GPIO_PIN_0
#define LED_ADC_PIN_PORT 	GPIOB
#define LED_CHANNEL       ADC_CHANNEL_7


#define NTC_ADC_PIN 			GPIO_PIN_4
#define NTC_ADC_PORT 			GPIOA
#define NTC_CHANNEL   		ADC_CHANNEL_2

#define Co2_ADC_PIN 			GPIO_PIN_1
#define Co2_ADC_PIN_PORT 	GPIOB
#define Co2_CHANNEL  		  ADC_CHANNEL_0




void ADC_Init(void);
uint32_t APP_ADCConvert(uint32_t Channel);



#endif


