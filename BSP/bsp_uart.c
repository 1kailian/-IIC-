#include "bsp_uart.h"

/**USART GPIO 
    PB4     ------> USART1_TX

*/
void USART_GPIO_Init(void)
{
	  std_gpio_init_t gpio_config = {0} ;
		std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOB);
		gpio_config.pin = UART_TX_PIN;
    gpio_config.mode = GPIO_MODE_ALTERNATE;
    gpio_config.pull = GPIO_PULLUP;
    gpio_config.output_type = GPIO_OUTPUT_PUSHPULL;
    gpio_config.alternate = GPIO_AF1_UART1;
    std_gpio_init(UART_PIN_PORT,&gpio_config);
	



}






void USART_Init(void)
{
	
		USART_GPIO_Init();
   
    std_rcc_apb2_clk_enable(RCC_PERIPH_CLK_UART1);              /* UART 时钟使能 */
    std_uart_init_t uart_confg = {0};                           /* UART 初始化 */
   
    uart_confg.baudrate   = USART_BAUDRATE;
    uart_confg.direction  = UART_DIRECTION_SEND_RECEIVE;
    uart_confg.wordlength = UART_WORDLENGTH_8BITS;
    uart_confg.stopbits   = UART_STOPBITS_1;
    uart_confg.parity     = UART_PARITY_NONE;
    std_uart_init(UART1,&uart_confg);
    std_uart_enable(UART1); 																    /* 使能UART */
	  NVIC_SetPriority(UART1_IRQn,NVIC_PRIO_1);   						    /* 使能UART中断 */	
    NVIC_EnableIRQ(UART1_IRQn);
	  std_uart_cr1_interrupt_enable(UART1,UART_CR1_INTERRUPT_RXNE);
}

void Uart_Send_Data(uint8_t *dat, uint16_t len)
{
	if(dat == NULL || len == 0)
	return;

	for(uint16_t i = 0; i < len; i++)
    {
       while(!std_uart_get_flag(UART1, UART_FLAG_TXE));        /* 等待发送寄存器为空（TXE标志置1） */
       std_uart_tx_write_data(UART1, dat[i]);                 /* 直接写入数据到发送寄存器（核心：调用 std_uart_tx_write_data） */
    }
    while(!std_uart_get_flag(UART1, UART_FLAG_TC));
    std_uart_clear_flag(UART1, UART_FLAG_TC);                // 清除发送完成标志
}


int fputc(int ch, FILE *f)
{
    uint8_t data = (uint8_t)ch;
    Uart_Send_Data(&data, 1);  // 调用发送函数
    return (ch);
}
