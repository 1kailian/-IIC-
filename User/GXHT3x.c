#include "GXHT3x.h"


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
* Function Name  : GXHT3xReset
* Description    : GXHT3x软复位
* Input          : None
* Output         : None
* Return         : None
****************************************************************************/
void GXHT3xReset(u8 addr)
{
	GXHT3x_StarT();
	GXHT3x_Send_Byte(addr << 1 |  write);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x30);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0xA2);
	GXHT3x_Wait_Ack();
	GXHT3x_StoP();
	delay_ms(10);	
}

/****************************************************************************
* Function Name  : GXHT3x_HeaterOpen
* Description    : 开启加热丝
* Input          : None
* Output         : None
* Return         : None
****************************************************************************/
void GXHT3x_HeaterOpen(u8 addr)
{
	GXHT3x_StarT();
	GXHT3x_Send_Byte(addr << 1 |  write);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x30);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x6D);
	GXHT3x_Wait_Ack();
	GXHT3x_StoP();	
}


/****************************************************************************
* Function Name  : GXHT3x_HeaterClose
* Description    : 关闭加热丝
* Input          : None
* Output         : None
* Return         : None
****************************************************************************/
void GXHT3x_HeaterClose(u8 addr)
{
	GXHT3x_StarT();
	GXHT3x_Send_Byte(addr << 1 |  write);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x30);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x66);
	GXHT3x_Wait_Ack();
	GXHT3x_StoP();	
}

/****************************************************************************
* Function Name  : GXHT3x_ReadSerialNumber(u8 addr,uint32_t	*serialNumber)
* Description    : 读取序列号
* Input          : None
* Output         : None
* Return         : None
****************************************************************************/
uint32_t	serialNumber = 0x00000000;

void GXHT3x_ReadSerialNumber(u8 addr,uint32_t	*serialNumber)
{
	unsigned char serialNumWords[6];
	
	GXHT3x_StarT();
	GXHT3x_Send_Byte(addr << 1 |  write);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x37);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x80);
	GXHT3x_Wait_Ack();
	GXHT3x_StoP();
	
	delay_ms(1);
	
	GXHT3x_StarT();
	GXHT3x_Send_Byte(addr<<1 | read);//写7位GXHT3x设备地址加0作为写取位,1为读取位
	
	if(GXHT3x_Wait_Ack()==0)
	{
		GXHT3x_SDA_in();
			
		serialNumWords[0]=GXHT3x_Read_Byte(1);
		serialNumWords[1]=GXHT3x_Read_Byte(1);
		serialNumWords[2]=GXHT3x_Read_Byte(1);
		serialNumWords[3]=GXHT3x_Read_Byte(1);
		serialNumWords[4]=GXHT3x_Read_Byte(1);
		serialNumWords[5]=GXHT3x_Read_Byte(0);
		GXHT3x_StoP();
		
		for(int i=0;i<6;i++)
		printf("%02X ",serialNumWords[i]);
		
		*serialNumber = ((uint32_t)serialNumWords[0] << 24);
		*serialNumber |= serialNumWords[1] << 16;
		*serialNumber |= serialNumWords[3] << 8;
		*serialNumber |= serialNumWords[4];
		
	}
	
}

/****************************************************************************
* Function Name  : GXHT3x_INIT
* Description    : 初始化GPIO.
* Input          : None
* Output         : None
* Return         : None
****************************************************************************/
void GXHT3x_INIT()
{	
	
		std_gpio_init_t gpio_config = {0};
	
	std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOB);

		
	/* 使能I2C GPIO时钟 */
	std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOA);
	
	/* 设置SCL SDA默认输出高电平 */
	std_gpio_set_pin(GPIO_GXHT3x_SCL, GXHT3x_SCL);
	std_gpio_set_pin(GPIO_GXHT3x_SDA, GXHT3x_SDA);
	
	/* 初始化I2C GPIO */
	gpio_config.pin = GXHT3x_SDA ;
	gpio_config.mode = GPIO_MODE_OUTPUT;
	gpio_config.output_type = GPIO_OUTPUT_OPENDRAIN;
	gpio_config.pull = GPIO_NOPULL;
	std_gpio_init(GPIO_GXHT3x_SDA, &gpio_config);

	/* 初始化I2C GPIO */
	gpio_config.pin = GXHT3x_SCL;
	gpio_config.mode = GPIO_MODE_OUTPUT;
	gpio_config.output_type = GPIO_OUTPUT_OPENDRAIN;
	gpio_config.pull = GPIO_NOPULL;
	std_gpio_init(GPIO_GXHT3x_SCL, &gpio_config);
	

	GXHT3x_SCL_H;
	GXHT3x_SDA_H;
	
	delay_ms(100);
	
	GXHT3xReset(GXHT3x_ADDRESS);										//软复位 ADDR接GND
}

/*******************************************************************************
* 函 数 名         : GXHT3x_SDA_OUT
* 函数功能		   : SDA输出配置	   
* 输    入         : 无
* 输    出         : 无
*******************************************************************************/
void GXHT3x_SDA_OUT()
{
	std_gpio_set_pin_mode(GPIO_GXHT3x_SDA, GXHT3x_SDA, GPIO_MODE_OUTPUT);
}

/*******************************************************************************
* 函 数 名         : GXHT3x_SDA_IN
* 函数功能		   : SDA输入配置	   
* 输    入         : 无
* 输    出         : 无
*******************************************************************************/
void GXHT3x_SDA_IN(void)
{
 std_gpio_set_pin_mode(GPIO_GXHT3x_SDA, GXHT3x_SDA, GPIO_MODE_INPUT);
}
void GXHT3x_SDA_in(void)
{
	 std_gpio_set_pin_mode(GPIO_GXHT3x_SDA, GXHT3x_SDA, GPIO_MODE_INPUT);
}

//产生起始信号
void GXHT3x_StarT(void)
{
	GXHT3x_SDA_OUT();
	
	GXHT3x_SDA_H;
	GXHT3x_SCL_H;
	delay_us(5);
	GXHT3x_SDA_L;
	delay_us(6);
	GXHT3x_SCL_L;
}

//产生停止信号
void GXHT3x_StoP(void)
{
   GXHT3x_SDA_OUT();

   GXHT3x_SCL_L;
   GXHT3x_SDA_L;
   GXHT3x_SCL_H;
   delay_us(6);
   GXHT3x_SDA_H;
   delay_us(6);
}

//主机产生应答信号ACK
void GXHT3x_Ack(void)
{
   GXHT3x_SCL_L;
   GXHT3x_SDA_OUT();
   GXHT3x_SDA_L;
   delay_us(2);
   GXHT3x_SCL_H;
   delay_us(5);
   GXHT3x_SCL_L;
}

//主机不产生应答信号NACK
void GXHT3x_NAck(void)
{
   GXHT3x_SCL_L;
   GXHT3x_SDA_OUT();
   GXHT3x_SDA_H;
   delay_us(2);
   GXHT3x_SCL_H;
   delay_us(5);
   GXHT3x_SCL_L;
}
//等待从机应答信号
//返回值：1 接收应答失败
//		  	0 接收应答成功
u8 GXHT3x_Wait_Ack(void)
{
	u8 tempTime=0;
	GXHT3x_SDA_IN();
	GXHT3x_SDA_H;
	delay_us(1);
	GXHT3x_SCL_H;
	delay_us(1);

	while(std_gpio_get_input_pin(GPIO_GXHT3x_SDA,GXHT3x_SDA))
	{
		tempTime++;
		delay_us(1);
		if(tempTime>250)
		{
			GXHT3x_StoP();
			return 1;
		}	 
	}
	GXHT3x_SCL_L;
	delay_us(1);
	return 0;
}
//GXHT3x 发送一个字节
void GXHT3x_Send_Byte(u8 txd)
{
	u8 i=0;
	GXHT3x_SDA_OUT();
	GXHT3x_SCL_L;//拉低时钟开始数据传输

	for(i=0;i<8;i++)
	{
		if((txd&0x80)>0) //0x80  1000 0000
			GXHT3x_SDA_H;
		else
			GXHT3x_SDA_L;

		txd<<=1;
		delay_us(1);
		GXHT3x_SCL_H;
		delay_us(2); //发送数据
		GXHT3x_SCL_L;
		delay_us(2);
	}
}

//GXHT3x 读取一个字节

u8 GXHT3x_Read_Byte(u8 ack)
{
   u8 i=0,receive=0;

   GXHT3x_SDA_in();		//设置数据线为输入模式
	
   for(i=0;i<8;i++)
   {
   	GXHT3x_SCL_L;			//SCL拉低，保证主机向数据线上，写入数据完成
		delay_us(2);
		GXHT3x_SCL_H;			//SCL拉高，数据线上数据保持稳定，从数据线上读取数据
		delay_us(3);
		 
		receive<<=1;
		
		if(std_gpio_get_input_pin(GPIO_GXHT3x_SDA,GXHT3x_SDA))
		   receive  |= 0x01;
		else
			receive	&= 0xfe;
		
		GXHT3x_SCL_L;			//拉低时钟线，为读取下一位数据做准备
		delay_us(1);	
   }

   	if(ack==0)
	   	GXHT3x_NAck();
	else
		GXHT3x_Ack();

	return receive;
}


void GXHT3x_read_result(u8 addr,float *temp,float *humi)
{
	u16 tem,hum;
	unsigned char buff[6];

	float Temperature=0;
	float Humidity=0;
		
	GXHT3x_StarT();
	GXHT3x_Send_Byte(addr<<1 | write);//写7位GXHT3x设备地址加0作为写取位,1为读取位
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x2C);
	GXHT3x_Wait_Ack();
	GXHT3x_Send_Byte(0x06);
	GXHT3x_Wait_Ack();
	GXHT3x_StoP();
	
	delay_ms(15);										//等待数据转换，这里不能省！
	
	GXHT3x_StarT();
	GXHT3x_Send_Byte(addr<<1 | read);//写7位GXHT3x设备地址加0作为写取位,1为读取位
	
	if(GXHT3x_Wait_Ack()==0)
	{
		GXHT3x_SDA_in();
			
		buff[0]=GXHT3x_Read_Byte(1);
		buff[1]=GXHT3x_Read_Byte(1);
		buff[2]=GXHT3x_Read_Byte(1);
		buff[3]=GXHT3x_Read_Byte(1);
		buff[4]=GXHT3x_Read_Byte(1);
		buff[5]=GXHT3x_Read_Byte(0);
		GXHT3x_StoP();
		
		if(CRC_8(buff, 2) == buff[2] && CRC_8(buff + 3, 2) == buff[5])
		{
			tem = ((buff[0]<<8) | buff[1]);//温度拼接
			hum = ((buff[3]<<8) | buff[4]);//湿度拼接
			/*转换实际温度*/
			Temperature= (175.0*(float)tem/65535.0-45.0) ;// T = -45 + 175 * tem / (2^16-1)
			Humidity= (100.0*(float)hum/65535.0);// RH = hum*100 / (2^16-1)
		}
		else
		{
			*temp = 0;
			*humi = 0;
		}
	}
	
	if((Temperature>=-45)&&(Temperature<=125)&&(Humidity>=0)&&(Humidity<=100))//过滤错误数据
	{
		*temp = Temperature;
		*humi = Humidity;
	}

	tem = 0;
	hum = 0;
}



