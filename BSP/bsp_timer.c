#include "bsp_timer.h"



/*
	PAO作为PWM浓度输出，复用TIM1_CH1
*/
void TIM_CH_GPIO_Init(void)                           /* 配置TIM1 CH1引脚（PA0） */
{
	  std_gpio_init_t tim1_gpio_init = {0};
    tim1_gpio_init.pin = TIM1_CH_PIN;
    tim1_gpio_init.mode = GPIO_MODE_ALTERNATE;       // 复用模式
    tim1_gpio_init.pull = GPIO_PULLUP;               // 上拉
    tim1_gpio_init.alternate = GPIO_AF2_TIM1;        /* 查阅手册确认复用功能编号 */ 
    std_gpio_init(TIM1_CH_PORT, &tim1_gpio_init);
}


/*
	定时器初始化
*/	
void TIM_Init(void)
{
	TIM_CH_GPIO_Init();
  std_rcc_apb2_clk_enable(RCC_PERIPH_CLK_TIM1);      /* 使能TIM1时钟 */
	std_tim_basic_init_t basic_init_struct = {0};
		
	basic_init_struct.prescaler = TIM_PER;        // 分频系数
  basic_init_struct.period = TIM_ARR;           // 自动重载值
  basic_init_struct.counter_mode=TIM_COUNTER_MODE_UP;// 向上计数模式
	basic_init_struct.clock_div = TIM_CLOCK_DTS_DIV1;  // 时钟分频
	basic_init_struct.repeat_counter = 0U; 
  std_tim_init(TIM1, &basic_init_struct);       // 初始化TIM1基本参数

  APP_TimPwmConfig();                                 /* 配置PWM输出 */
	
  std_tim_arrpreload_enable(TIM1);
	
	std_tim_moen_enable(TIM1);
  std_tim_enable(TIM1);
//	APP_TimPwmConfig();
}

/*
	PWM输出
*/
void APP_TimPwmConfig(void)
{
	
	  std_tim_output_compare_init_t oc_config_struct = {0};

    /* 配置通道1输出模式为PWM1模式 */
    oc_config_struct.output_compare_mode = TIM_OUTPUT_MODE_PWM1;         // 对应原HAL的TIM_OCMODE_PWM1
    oc_config_struct.output_pol = TIM_OUTPUT_POL_HIGH;                   // 对应原HAL的TIM_OCPOLARITY_LOW（低电平有效）
    oc_config_struct.pulse = 512U;                                       // 初始占空比（50%）
    oc_config_struct.output_state = TIM_OUTPUT_ENABLE;                   // 使能输出
		oc_config_struct.output_negtive_state = TIM_OUTPUT_NEGTIVE_DISABLE;  // 禁止互补输出
    oc_config_struct.output_idle_state = TIM_OUTPUT_IDLE_RESET; 
    std_tim_output_compare_init(TIM1, &oc_config_struct, TIM1_CH_CHL);
	


}

/*
		设置占空比
*/
void PWM_Set_CCR(uint16_t value)
{
	 if (value > 0xFFFFU)																  // 限制最大值，避免溢出
		{
       value = 0xFFFFU;  
    } 
    std_tim_set_ccx_value(TIM1, TIM1_CH_CHL, value);    // 核心功能：更新TIM1_CH1的比较值（占空比）
 
}





