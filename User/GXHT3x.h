#ifndef _GXHT3x_H
#define _GXHT3x_H

#include "main.h"

typedef uint32_t  u32;
typedef uint16_t  u16;
typedef uint8_t   u8;

#define GXHT3x_ADDRESS 0x44

//如果移植程序时只要改一下三个地方就行了
/* 定时使用的IO口 */
#define GXHT3x_SCL GPIO_PIN_2  
#define GXHT3x_SDA GPIO_PIN_7	  
#define GPIO_GXHT3x_SCL GPIOB
#define GPIO_GXHT3x_SDA GPIOA

#define GXHT3x_SCL_H std_gpio_set_pin(GPIO_GXHT3x_SCL, GXHT3x_SCL)
#define GXHT3x_SCL_L std_gpio_reset_pin(GPIO_GXHT3x_SCL, GXHT3x_SCL)

#define GXHT3x_SDA_H std_gpio_set_pin(GPIO_GXHT3x_SDA, GXHT3x_SDA)
#define GXHT3x_SDA_L std_gpio_reset_pin(GPIO_GXHT3x_SDA, GXHT3x_SDA)

/* 声明全局函数 */

void GXHT3xReset(u8 addr);
void GXHT3x_HeaterOpen(u8 addr);
void GXHT3x_HeaterClose(u8 addr);

void GXHT3x_INIT(void);
void GXHT3x_SDA_in(void);
void GXHT3x_SDA_OUT(void);
void GXHT3x_SDA_IN(void);
void GXHT3x_StarT(void);
void GXHT3x_StoP(void);
void GXHT3x_Ack(void);
void GXHT3x_NAck(void);
u8   GXHT3x_Wait_Ack(void);
void GXHT3x_Send_Byte(u8 txd);
u8   GXHT3x_Read_Byte(u8 ack);
void GXHT3x_read_result(u8 addr,float *temp,float *humi);


void GXHT3x_ReadSerialNumber(u8 addr,uint32_t	*serialNumber);

extern uint32_t	serialNumber ;

#endif
