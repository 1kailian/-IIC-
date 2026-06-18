#include "bsp_adc.h"



void bsp_adc_software_calibrate(void);
void bsp_adc_config_channel(uint32_t Channel, uint32_t Rank);


void ADC_GPIO_Init(void)
{
	  std_gpio_init_t adc_gpio_config = {0};

    adc_gpio_config.pin = LED_ADC_PIN;
    adc_gpio_config.mode = GPIO_MODE_ANALOG;
    adc_gpio_config.pull = GPIO_NOPULL;
		std_gpio_init(LED_ADC_PIN_PORT, &adc_gpio_config);
	
		adc_gpio_config.pin = NTC_ADC_PIN;
    adc_gpio_config.mode = GPIO_MODE_ANALOG;
    adc_gpio_config.pull = GPIO_NOPULL;
		std_gpio_init(NTC_ADC_PORT, &adc_gpio_config);
	
		adc_gpio_config.pin = Co2_ADC_PIN;
    adc_gpio_config.mode = GPIO_MODE_ANALOG;
    adc_gpio_config.pull = GPIO_NOPULL;
		std_gpio_init(Co2_ADC_PIN_PORT, &adc_gpio_config);
	
	
}



void ADC_Init(void)
{
		ADC_GPIO_Init();

		std_rcc_apb2_clk_enable(RCC_PERIPH_CLK_ADC); 						   /* 使能ADC时钟 */
		std_adc_clock_config(ADC_CK_DIV1);   										   /* ADC_CK时钟为PCLK的1分频 */
		std_adc_trig_sw(); 														 			       /* 软件触发ADC */
		std_adc_conversion_mode_config(ADC_SINGLE_CONVER_MODE);    /* 单次转换模式 */
    std_adc_sampt_time_config(ADC_SAMPTIME_239CYCLES);         /* 采样时间配置，239个周期*/
		std_adc_fix_sequence_channel_disable(ADC_CHANNEL_ALL);	   /* 禁用所有通道 */
    std_adc_enable(); 																		     /* 使能ADC */
    std_adc_interrupt_disable(ADC_INTERRUPT_EOC | ADC_INTERRUPT_EOS |ADC_INTERRUPT_EOSAMP);    /* ADC校准前,需要禁止ADC的EOC/EOS/EOSAMP中断 */
	  bsp_adc_software_calibrate(); 	 /*ADC校准*/
}

/**
* @brief  提升ADC校准系数的精度
* @retval 无
*/
void bsp_adc_software_calibrate(void)
{
    int32_t get_calfact = 0;
    
    std_adc_calibration_enable();  														  /* 使能校准 */
    while(std_adc_get_flag(ADC_FLAG_EOCAL) == 0U);  					  /* 等待校准完成 */
    std_adc_clear_flag(ADC_FLAG_ALL);   									 			/* 清除ADC转换状态，确保之前状态不影响转换 */
    get_calfact = std_adc_get_calibration_factor();
    if(get_calfact & ADC_CALFACT_CALFACT_5) 							 			/* 判断校准系数符号位 */
    {
        get_calfact = get_calfact | 0xFFFFFFE0;   						  /* 校准系数是负值，转换成32位有符号负数，方便计算 */
    }
    
    get_calfact = get_calfact - (*(int32_t *)(0x1FFF03CC));    	/* 校准系数减去ADC补偿值获取新的校准系数 */
    if(get_calfact > (31)) 			 														    /* 判断校准系数是否超限 */
    {
        get_calfact = (31);
    }
    else if(get_calfact < (-31))
    {
        get_calfact = (-31);
    }
    std_adc_calibration_factor_config(get_calfact);
}





uint32_t APP_ADCConvert(uint32_t Channel)
{
	
    uint32_t AD_Value = 0;

    if(std_adc_get_enable_status() != 0U)                   /* 禁用ADC（如果已使能），用于重新配置通道 */
    {
        std_adc_disable();
    }
    bsp_adc_config_channel(Channel, 1U);                    /* 配置通道排名和通道号 */
    std_adc_enable();                                       /* 使能ADC并启动转换 */
    std_adc_start_conversion();
    while(std_adc_get_flag(ADC_FLAG_EOC) == 0U);            /* 等待转换完成 */
    std_adc_clear_flag(ADC_FLAG_EOC);                       /* 清除EOC标志 */
    AD_Value = (uint32_t)std_adc_get_conversion_value();    /* 获取ADC值 */
    std_adc_disable();                                      /* 禁用ADC，清除通道配置 */
    bsp_adc_config_channel(Channel, 0U);                    /* 清除选择的通道（设置为无排名） */
    return AD_Value;
}


void bsp_adc_config_channel(uint32_t Channel, uint32_t Rank)
{

    if(Rank == 1U)
    {
        if(Channel == ADC_CHANNEL_VBGR)  												/* VBGR通道需要先使能内部VBGR模块（底层特殊要求） */
        {
            std_adc_internal_channel_vbgr_enable();
            std_delayus(ADC_VBGR_CHANNEL_DELAY); 								// 等待VBGR稳定（底层定义的延迟）
        }
        std_adc_fix_sequence_channel_disable(ADC_CHANNEL_ALL);  /* 先禁用所有通道，避免多通道冲突（底层推荐操作） */
        std_adc_fix_sequence_channel_enable(Channel);           /* 启用目标通道 */
    }
    else
    {
        std_adc_fix_sequence_channel_disable(Channel);          /* 清除通道：禁用指定通道 */
        if(Channel == ADC_CHANNEL_VBGR)                         /* 新增：VBGR通道禁用时关闭内部VBGR模块 */
        {
            std_adc_internal_channel_vbgr_disable();
        }
    }
}






