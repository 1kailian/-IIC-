#ifndef __MAIN_H
#define __MAIN_H

#include "ciu32f003_std.h"

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "app_main.h"
#include "GXHT3x.h"
#include "GXHT4x.h"

#include "bsp_delay.h"
#include "bsp_gpio.h"
#include "bsp_i2c.h"
#include "SHT30x.h"



#define HT_SLAVE_TYPE  0  // 0Ϊ30 1Ϊ40 ��ʪ���ͺ�



extern void FLASH_Program_Page(uint32_t Address, uint32_t * DataAddress);

#endif


