#ifndef _XLINK_UART_H
#define _XLINK_UART_H
#include "main.h"

typedef struct Content *Content_t;

//16 0B 1F 00 00 02 C3 04 B9 02 F9 00 A9 9A  四方参考
#define SN1	(0)
#define SN2	(0x02c3)
#define SN3	(0x4B9)
#define SN4	(0x02F9)
#define SN5	(0x00A9)

void Uart1TRx_Init(void);
void CustomerWriteCo2Zero(Content_t ctx,uint32_t dat,uint16_t temp,uint16_t bkg);

#endif