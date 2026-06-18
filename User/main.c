/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2026-06-04 15:54:07
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2026-06-05 10:30:19
 * @FilePath: \HT_CIU32 - 8p - 兼容炜盛协议_硬件IIC\User\main.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "main.h"

static void SystemClockConfig(void);
int main(void)
{

	
  SystemClockConfig(); 


	SysTick_Init();
	BSP_GPIO_Init();
	delay_ms(3000);//延时等待传感器上电稳定
	GXHT4x_GPIO_INIT();   /* 初始化 GXHT 传感器通信引脚(软件IIC) */
	SHT30x_Init();        /* 初始化 I2C1 从机, 模拟 SHT30 传感器 */
	IWDG_Init();

	app_main();

}


static void SystemClockConfig(void)
{
//	uint32_t ahbdiv_tmp;
    
    /* 设置Flash读访问等待时间 */
    std_flash_set_latency(FLASH_LATENCY_1CLK);

    /* 使能RCH */
    std_rcc_rch_enable();
    while(!std_rcc_get_rch_ready());
    
    std_rcc_set_sysclk_source(RCC_SYSCLK_SRC_RCH);
    while(std_rcc_get_sysclk_source() != RCC_SYSCLK_SRC_STATUS_RCH);
    

    /* 设置AHB分频因子 */
    std_rcc_set_ahbdiv(RCC_HCLK_DIV1);
    /* 设置APB分频因子 */
    std_rcc_set_apbdiv(RCC_PCLK_DIV1);
    

	 SystemCoreClock = RCH_VALUE;
	 SystemCoreClockUpdate();  
}
