#include "bsp_delay.h"
/*
		滴答定时器初始化		
*/
void SysTick_Init(void)
{
	SysTick_Config(SystemCoreClock/1000);
	
	
	NVIC_SetPriority(SysTick_IRQn,1);
	NVIC_EnableIRQ(SysTick_IRQn);

}



/*
		滴答定时器中断
			1ms 一次
*/
volatile uint32_t SysTickCnt =0;
void SysTick_Handler(void)
{
	SysTickCnt++;
	Callback1ms();
}

void delay_ms(uint16_t ms)
{
	uint32_t wait;
	wait = ms+SysTickCnt;
	while(wait > SysTickCnt);
}	


void delay_us(uint16_t us)
{
	while( us --);
}



/*
		看门狗配置  超时时间1s 
*/
void IWDG_Init(void)  // 初始化看门狗
{
    std_rcc_rcl_enable();
    while(std_rcc_get_rcl_ready() != RCC_CSR2_RCLRDY);
    std_iwdg_write_access_enable();                              /* 使能IWDG的写权限 */
    std_iwdg_set_overflow_period(IWDG_OVERFLOW_PERIOD_2048);     /* 配置IWDG参数 */
    std_iwdg_refresh();                                          /* 写入重载值,使配置参数生效 */
    std_iwdg_start();                                            /* IWDG使能 */     
}



