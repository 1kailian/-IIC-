#ifndef _UART_H_
#define _UART_H_

#include "main.h"

#define UART_PIN_PORT  GPIOB
#define UART_TX_PIN    GPIO_PIN_6 


#define USART_BAUDRATE                    9600         //串口波特率
#define Usart1Send     Uart_Send_Data

#define UART1_TXDBUF_MAX	128
#define UART1_RXDBUF_MAX	64



struct UART1TR
{
    uint8_t  TxdBuf[UART1_TXDBUF_MAX];
    uint8_t  RxdBuf[UART1_RXDBUF_MAX];
	  uint8_t  RxCountLen;			        	//接收数组长度
	  uint8_t  RxStatus;       		        //接收状态标记
    uint8_t  RxLen;                     //接收数据长度
    uint8_t  RxLenBK;
    uint8_t  ChkSum;
    uint8_t  FlagRecOK;
		uint8_t  FlagRecSFOK;
		uint8_t  RecZH06OK;//炜盛协议
		uint8_t	 FlagRecCo2A;//CO2 A 协议
		uint8_t	 FlagRecCo2S8;//CO2 S8 协议
    uint8_t  ChkSum2;
};

extern struct UART1TR strUart1;
//extern UART_HandleTypeDef UartHandle;

void PushUartData(uint8_t dat);
void USART_Init(void);
void Uart_Send_Data(uint8_t *dat, uint16_t len);


#endif
