/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2026-06-04 15:54:07
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2026-06-08 15:08:48
 * @FilePath: \HT_CIU32 - 8p - 兼容炜盛协议_硬件IIC\User\GXHT4x.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef _GXHT4x_H
#define _GXHT4x_H

#include "main.h"

typedef uint32_t  u32;
typedef uint16_t  u16;
typedef uint8_t   u8;
/* sensor measurement commands*/

#define GXHT4x_CMD_MEASURE_HPM 0xFD
#define GXHT4x_CMD_MEASURE_LPM 0xE0
#define GXHT4x_CMD_READ_SERIAL 0x89
#define GXHT4x_CMD_RESET 			 0x94

#define GXHT4x_ADDRESS 0x44


//如果移植程序时只要改一下三个地方就行了
/* 定时使用的IO口 */
#define GXHT4x_SCL GPIO_PIN_2  
#define GXHT4x_SDA GPIO_PIN_7	  
#define GPIO_GXHT4x_SCL GPIOB
#define GPIO_GXHT4x_SDA GPIOA

#define GXHT4x_SCL_H std_gpio_set_pin(GPIO_GXHT4x_SCL, GXHT4x_SCL)
#define GXHT4x_SCL_L std_gpio_reset_pin(GPIO_GXHT4x_SCL, GXHT4x_SCL)

#define GXHT4x_SDA_H std_gpio_set_pin(GPIO_GXHT4x_SDA, GXHT4x_SDA)
#define GXHT4x_SDA_L std_gpio_reset_pin(GPIO_GXHT4x_SDA, GXHT4x_SDA)


extern void GXHT4x_GPIO_INIT(void);
extern void GXHT4xReset(u8 GXHT4X_ADDRESS);
extern void GXHT4x_read_result(u8 GXHT4X_ADDRESS, float *GXHT4x_TEMP,float *GXHT4x_HUMI);

#endif


