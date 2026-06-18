#include "bsp_gpio.h"



void BSP_GPIO_Init(void)
{
	
		std_gpio_init_t gpio_config = {0};
	/*
		开启GPIO A、B、C 时钟
	*/
	  std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOA);
	  std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOB);
	  std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOC);
//	
//	/*
//		初始化LED引脚
//	*/
//		gpio_config.pin = LED_PIN;
//    gpio_config.mode = GPIO_MODE_OUTPUT;      
//    gpio_config.pull = GPIO_PULLUP;          
//    gpio_config.output_type = GPIO_OUTPUT_PUSHPULL;  // 推挽输出    
//    std_gpio_init(LED_PORT, &gpio_config);
////		CloseIR();
//	
//	/*
//		初始化CA引脚
//	*/
//		gpio_config.pin = CO2CA_PIN;
//    gpio_config.mode = GPIO_MODE_INPUT;      
//    gpio_config.pull = GPIO_PULLUP;          
////    gpio_config.output_type = GPIO_OUTPUT_PUSHPULL;  // 推挽输出    
//    std_gpio_init(CO2CA_PORT, &gpio_config);
////		OpenCA();
//	/*
//		初始化RT引脚
//	*/
////		gpio_config.pin = CO2RT_PIN;
////    gpio_config.mode = GPIO_MODE_OUTPUT;      
////    gpio_config.pull = GPIO_PULLUP;          
////    gpio_config.output_type = GPIO_OUTPUT_PUSHPULL;  // 推挽输出    
////    std_gpio_init(CO2RT_PORT, &gpio_config);
//	
//	/*
//		初始化报警引脚
//	*/
//		gpio_config.pin = ALARM_PIN;
//    gpio_config.mode = GPIO_MODE_OUTPUT;      
//    gpio_config.pull = GPIO_PULLUP;          
//    gpio_config.output_type = GPIO_OUTPUT_PUSHPULL;  // 推挽输出    
//    std_gpio_init(ALARM_PORT, &gpio_config);

	/*
		初始化调试引脚 PB0(传感器读取指示)、PB1(I2C 指令指示)
		默认输出高电平
	*/
		gpio_config.pin = DBG_PB0_PIN;
    gpio_config.mode = GPIO_MODE_OUTPUT;
    gpio_config.pull = GPIO_NOPULL;
    gpio_config.output_type = GPIO_OUTPUT_PUSHPULL;
    std_gpio_init(DBG_PB0_PORT, &gpio_config);
    std_gpio_set_pin(DBG_PB0_PORT, DBG_PB0_PIN);   /* 默认高电平 */

		gpio_config.pin = DBG_PB1_PIN;
    gpio_config.mode = GPIO_MODE_OUTPUT;
    gpio_config.pull = GPIO_NOPULL;
    gpio_config.output_type = GPIO_OUTPUT_PUSHPULL;
    std_gpio_init(DBG_PB1_PORT, &gpio_config);
    std_gpio_set_pin(DBG_PB1_PORT, DBG_PB1_PIN);   /* 默认高电平 */
}





