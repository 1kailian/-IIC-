#include "GXHT4x.h"


#define write 0
#define read  1

/*
* @name   CRC_8
* @brief  CRC-8校验
* @param  Crc_ptr -> 校验数据首地址
		LEN     -> 校验数据长度
* @retval CRC_Value -> 校验值      
*/
static uint8_t CRC_8(uint8_t *Crc_ptr,uint8_t LEN)
{
	uint8_t CRC_Value = 0xFF;
	uint8_t i = 0,j = 0;

	for(i=0;i<LEN;i++)
	{
		CRC_Value ^= *(Crc_ptr+i);
		for(j=0;j<8;j++)
		{
			if(CRC_Value & 0x80)
				CRC_Value = (CRC_Value << 1) ^ 0x31;
			else
				CRC_Value = (CRC_Value << 1);
		}
	}
	return CRC_Value;
}


/****************************************************************************
* Function Name  : GXHT4x_GPIO_INIT
* Description    : 初始化GPIO.
* Input          : None
* Output         : None
* Return         : None
****************************************************************************/
void GXHT4x_GPIO_INIT(void)
{	
	
	std_gpio_init_t gpio_config = {0};
	
	std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOB);

		
	/* 使能I2C GPIO时钟 */
	std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOA);
	
	/* 设置SCL SDA默认输出高电平 */
	std_gpio_set_pin(GPIO_GXHT4x_SCL, GXHT4x_SCL);
	std_gpio_set_pin(GPIO_GXHT4x_SDA, GXHT4x_SDA);
	
	/* 初始化I2C GPIO */
	gpio_config.pin = GXHT4x_SDA;
	gpio_config.mode = GPIO_MODE_OUTPUT;
	gpio_config.output_type = GPIO_OUTPUT_OPENDRAIN;
	gpio_config.pull = GPIO_NOPULL;
	std_gpio_init(GPIO_GXHT4x_SDA, &gpio_config);

	gpio_config.pin = GXHT4x_SCL;
	gpio_config.mode = GPIO_MODE_OUTPUT;
	gpio_config.output_type = GPIO_OUTPUT_OPENDRAIN;
	gpio_config.pull = GPIO_NOPULL;
	std_gpio_init(GPIO_GXHT4x_SCL, &gpio_config);

	delay_ms(100);									//等待系统电源稳定
	
	GXHT4xReset(GXHT4x_CMD_RESET);	//软件复位 确保芯片已就绪
}

/*******************************************************************************
* 函 数 名         : GXHT4x_SDA_OUT
* 函数功能		     : SDA输出配置	   
* 输    入         : 无
* 输    出         : 无
*******************************************************************************/
void GXHT4x_SDA_OUT(void)
{
	std_gpio_set_pin_mode(GPIO_GXHT4x_SDA, GXHT4x_SDA, GPIO_MODE_OUTPUT);
}

/*******************************************************************************
* 函 数 名         : GXHT4x_SDA_IN
* 函数功能		   	 : SDA输入配置	   
* 输    入         : 无
* 输    出         : 无
*******************************************************************************/
void GXHT4x_SDA_IN(void)
{
    std_gpio_set_pin_mode(GPIO_GXHT4x_SDA, GXHT4x_SDA, GPIO_MODE_INPUT);
}

void GXHT4x_SDA_in(void)
{
    std_gpio_set_pin_mode(GPIO_GXHT4x_SDA, GXHT4x_SDA, GPIO_MODE_INPUT);
}


//产生起始信号
void GXHT4x_StarT(void)
{
  GXHT4x_SDA_OUT();
	
	GXHT4x_SDA_H;
	GXHT4x_SCL_H;
	delay_us(5);
	GXHT4x_SDA_L;
	delay_us(6);
	GXHT4x_SCL_L;
}

//产生停止信号
void GXHT4x_StoP(void)
{
	
   GXHT4x_SDA_OUT();

   GXHT4x_SCL_L;
   GXHT4x_SDA_L;
   GXHT4x_SCL_H;
   delay_us(6);
   GXHT4x_SDA_H;
   delay_us(6);
}

//主机产生应答信号ACK
void GXHT4x_Ack(void)
{
   GXHT4x_SCL_L;
   GXHT4x_SDA_OUT();
   GXHT4x_SDA_L;
   delay_us(2);
   GXHT4x_SCL_H;
   delay_us(5);
   GXHT4x_SCL_L;
}

//主机不产生应答信号NACK
void GXHT4x_NAck(void)
{
   GXHT4x_SCL_L;
   GXHT4x_SDA_OUT();
   GXHT4x_SDA_H;
   delay_us(2);
   GXHT4x_SCL_H;
   delay_us(5);
   GXHT4x_SCL_L;
}
//等待从机应答信号
//返回值：1 接收应答失败
//		  	0 接收应答成功
u8 GXHT4x_Wait_Ack(void)
{
	u8 tempTime=0;
	GXHT4x_SDA_IN();
	GXHT4x_SDA_H;
	delay_us(1);
	GXHT4x_SCL_H;
	delay_us(1);

	while(std_gpio_get_input_pin(GPIO_GXHT4x_SDA,GXHT4x_SDA))
	{
		tempTime++;
		delay_us(1);
		if(tempTime>250)
		{
			GXHT4x_StoP();
			return 1;
		}	 
	}
	GXHT4x_SCL_L;
	delay_us(1);
	return 0;
}
//GXHT4x 发送一个字节
void GXHT4x_Send_Byte(u8 txd)
{
	u8 i=0;
	GXHT4x_SDA_OUT();
	GXHT4x_SCL_L;//拉低时钟开始数据传输

	for(i=0;i<8;i++)
	{
		if((txd&0x80)>0) //0x80  1000 0000
		{
			GXHT4x_SDA_H;
		}
		else
		{
			GXHT4x_SDA_L;
			
		}
			

		txd<<=1;
		delay_us(1);
		GXHT4x_SCL_H;
		delay_us(2); //发送数据
		GXHT4x_SCL_L;
		delay_us(2);
	}
}

//GXHT4x 读取一个字节

u8 GXHT4x_Read_Byte(u8 ack)
{
   u8 i=0,receive=0;

   GXHT4x_SDA_in();		//设置数据线为输入模式
	
   for(i=0;i<8;i++)
   {
   	GXHT4x_SCL_L;			//SCL拉低，保证主机向数据线上，写入数据完成
		delay_us(2);
		GXHT4x_SCL_H;			//SCL拉高，数据线上数据保持稳定，从数据线上读取数据
		 delay_us(3);
		 	
		receive<<=1;
		 
		if(std_gpio_get_input_pin(GPIO_GXHT4x_SDA,GXHT4x_SDA))
			receive  |= 0x01;
		else
			receive	&= 0xfe;
		
		GXHT4x_SCL_L;			//拉低时钟线，为读取下一位数据做准备
		delay_us(1);	
   }

   	if(ack==0)
	   	GXHT4x_NAck();
		else
			GXHT4x_Ack();

	return receive;
}

void GXHT4x_read_result(u8 GXHT4X_ADDRESS, float *GXHT4x_TEMP,float *GXHT4x_HUMI)
{
	u16 tem,hum;
	unsigned char buff[6];
	float temperature,humidity;
	
	GXHT4x_StarT();
	GXHT4x_Send_Byte(GXHT4X_ADDRESS <<1 | write);//写7位GXHT4x设备地址加0作为写取位,1为读取位
	GXHT4x_Wait_Ack();
	GXHT4x_Send_Byte(GXHT4x_CMD_MEASURE_HPM);
	GXHT4x_Wait_Ack();
	GXHT4x_StoP();
	
	delay_ms(10);																//等待芯片完成数据转换
	
	GXHT4x_StarT();
	GXHT4x_Send_Byte(GXHT4X_ADDRESS <<1 | read);//写7位GXHT4x设备地址加0作为写取位,1为读取位
	
	if(GXHT4x_Wait_Ack()==0)
	{
		GXHT4x_SDA_in();		
		buff[0]=GXHT4x_Read_Byte(1);
		buff[1]=GXHT4x_Read_Byte(1);
		buff[2]=GXHT4x_Read_Byte(1);
		buff[3]=GXHT4x_Read_Byte(1);
		buff[4]=GXHT4x_Read_Byte(1);
		buff[5]=GXHT4x_Read_Byte(0);
		GXHT4x_StoP();
			
		if(CRC_8(buff, 2) == buff[2] && CRC_8(buff + 3, 2) == buff[5])
		{
			tem = ((buff[0]<<8) | buff[1]);//温度拼接
			hum = ((buff[3]<<8) | buff[4]);//湿度拼接
		
			temperature = 175.0 * (float)tem / 65535.0 - 45.0 ;	// T = -45 + 175 * tem / (2^16)
			humidity = 125.0 * (float)hum / 65535.0 - 6;			// RH = -6 + 125 * hum / (2^16)
		
			if(humidity >= 100)
				humidity = 100;
				
			if((temperature>=-45&&temperature<=125)&&(humidity>=0 && humidity<=100))//过滤错误数据
			{
				*GXHT4x_TEMP = temperature;
				*GXHT4x_HUMI = humidity;		
			}
			
		}
		else
		{
			*GXHT4x_TEMP = 0;
			*GXHT4x_HUMI = 0;
		}
	}
	
	tem = 0;
	hum = 0;
	
}


/****************************************************************************
* Function Name  : GXHT4xReset
* Description    : GXHT4x软复位
* Input          : None
* Output         : None
* Return         : None
****************************************************************************/
void GXHT4xReset(u8 GXHT4X_ADDRESS)
{
	GXHT4x_StarT();
	GXHT4x_Send_Byte(GXHT4X_ADDRESS << 1 |  write);
	GXHT4x_Wait_Ack();
	GXHT4x_Send_Byte(GXHT4X_ADDRESS);
	GXHT4x_Wait_Ack();
	GXHT4x_StoP();
	delay_ms(1);
}

