#include "xlink_uart.h"

struct UART1TR strUart1;


void CustomerSF_SetCommand(Content_t ctx, uint8_t dat);
void CustomerZH_SetCommand(Content_t ctx,uint8_t dat);
	
void Uart1_SendDust6_Auto(Content_t ctx);	
void Uart1_SendDust7_Auto(Content_t ctx);
void CustomerWriteCo2Bkv(Content_t ctx,unsigned short dat);
static void Co2SetParm(Content_t ctx,uint8_t ifAutoCali,uint8_t caliCycle);
void Uart1_SendCo2Version(Content_t ctx);
void Uart1_SendCo2SNCode(Content_t ctx);

void CustomerCO2A_SetCommand(Content_t ctx,uint8_t dat);
void Uart1_SendCo2APPM(Content_t ctx);
void Uart1_SetCo2AZero(Content_t ctx);

void CustomerCO2S8_SetCommand(Content_t ctx,uint8_t dat);
void Uart1_S8(Content_t ctx);
void Uart1_S8_ABC(Content_t ctx);
void Uart1_S8_Buff(Content_t ctx,uint16_t buff);
void Uart1_SetCo2AutoCali(Content_t ctx);
void Uart1_S8_HR(Content_t ctx);

void Uart3_Rack(void);
void Uart4_Rack(void);
void Uart6_Rack(void);
void Uart7_Rack(void);
void Uart1_SendDust3_Auto(Content_t ctx);

void CmdReadCo2SensorData(Content_t ctx);
static void CmdWriteCo2Zero(Content_t ctx);
static void CmdSetCo2ParamRom(Content_t ctx);
static void CmdCo2WriteErrCode(Content_t ctx);
static void cmdCo2WriteVersion(Content_t ctx);
static void CmdCo2ReadFlash(Content_t ctx);
//static void CmdSetCo2TCParamRom(Content_t ctx);
static void CmdSetCo2K1ParamRom(Content_t ctx);

static struct
{
    unsigned char command;
    const char *doc;
    void (*WorkFrame)(Content_t ctx);
} gs_UartFrame[] =
{
	{0x26, "Read", CmdReadCo2SensorData},//Co2 内部协议
	{0x20,"WriteCo2CaliZeor",CmdWriteCo2Zero},
	{0x21,"WriteCo2CaliZeor",CmdSetCo2ParamRom},
	{0x22,"WriteVersion",CmdCo2WriteErrCode},
	{0x25,"WriteVersion",cmdCo2WriteVersion},
	{0x27,"ReadCo2ErrCode",CmdCo2ReadFlash},
	{0x28,"WriteCo2CaliTC",CmdSetCo2K1ParamRom},
  {0, NULL, NULL},
};

void Cali_Command(uint8_t command)
{
    int tmp = 0;
    Content_t ctx = NULL;
    ctx = GetCtx();

    for(tmp = 0;; tmp++)
    {
        if(gs_UartFrame[tmp].command == 0)
        {
            break;
        }
        if(gs_UartFrame[tmp].command == command)
        {
            gs_UartFrame[tmp].WorkFrame(ctx);
            break;
        }
    }
}


void Uart1TRx_Init(void)
{
	memset((char*)&strUart1,0,sizeof(strUart1));
}

//void Uart1_RxData_Handle(Content_t ctx)	//
//{	
//	if(ctx->collect	==	E_COLL_NONE){
//		if(strUart1.FlagRecOK == 1)
//		{
//				Cali_Command(strUart1.RxdBuf[0]);        
//				strUart1.FlagRecOK = 0;			//处理完成后清除标识
//							
//		}

//		else if(strUart1.FlagRecSFOK == 1)
//		{
//			strUart1.FlagRecSFOK = 0;
//			CustomerSF_SetCommand(ctx, strUart1.RxdBuf[0]);	
//		}

//		else if(strUart1.RecZH06OK == 1){
//			strUart1.RecZH06OK = 0;
//			CustomerZH_SetCommand(ctx,strUart1.RxdBuf[1]);
//		}

//		else if(strUart1.FlagRecCo2A == 1){
//			strUart1.FlagRecCo2A = 0;
//			CustomerCO2A_SetCommand(ctx,strUart1.RxdBuf[0]);
//		}
//		else if(strUart1.FlagRecCo2S8 == 1){
//			strUart1.FlagRecCo2S8 = 0;
//			CustomerCO2S8_SetCommand(ctx,strUart1.RxdBuf[0]);
//		}
//	}
//}

void Uart1_RxData_Handle(Content_t ctx)	//
{	
	if(strUart1.FlagRecOK == 1)
	{
		if(strUart1.RxdBuf[0]	==	0x26){
			if(ctx->collect	==	E_COLL_NONE){
				Cali_Command(strUart1.RxdBuf[0]);        
				strUart1.FlagRecOK = 0;			//处理完成后清除标识
			}			
		}	
		else {
			Cali_Command(strUart1.RxdBuf[0]);        
			strUart1.FlagRecOK = 0;			//处理完成后清除标识
		}
	}
	else if(strUart1.FlagRecSFOK == 1)
	{
		strUart1.FlagRecSFOK = 0;
		CustomerSF_SetCommand(ctx, strUart1.RxdBuf[0]);	
	}

	else if(strUart1.RecZH06OK == 1){
		strUart1.RecZH06OK = 0;
		CustomerZH_SetCommand(ctx,strUart1.RxdBuf[1]);
	}

	else if(strUart1.FlagRecCo2A == 1){
		strUart1.FlagRecCo2A = 0;
		CustomerCO2A_SetCommand(ctx,strUart1.RxdBuf[0]);
	}
	else if(strUart1.FlagRecCo2S8 == 1){
		strUart1.FlagRecCo2S8 = 0;
		CustomerCO2S8_SetCommand(ctx,strUart1.RxdBuf[0]);
	}
}
//**********************************四方协议*******************************//
void CustomerSF_SetCommand(Content_t ctx, uint8_t dat)	//SF
{
	ctx->AutoSendFlag = 0;	
		if(dat == 0x01)			//Co2 协议读取浓度
		{
			Uart1_SendDust6_Auto(ctx);	
		}
				else if(dat == 0x02)			//Co2 协议读取温度
		{
			Uart1_SendDust7_Auto(ctx);	
		}
		else if(dat == 0x03){//Co2 协议用户标定
			CustomerWriteCo2Bkv(ctx,(strUart1.RxdBuf[1]<<8) + strUart1.RxdBuf[2]);
		}
		else if(dat == 0x10){//Co2 协议用户标定
			Co2SetParm(ctx,strUart1.RxdBuf[2],strUart1.RxdBuf[3]);
		}
		else if(dat == 0x1E){//Co2 协议读取版本号
			Uart1_SendCo2Version(ctx);	
		}
		else if(dat == 0x1F){
			Uart1_SendCo2SNCode(ctx);
		}
}

/******************************************************************************
 * FunctionName : CustomerZH_SetCommand
 * Description  : 炜盛传感器协议
 * Parameters   : NULL
 * Returns      : NULL
						strUart1.RxdBuf[0]  == 0x01  
						dat == 0x86 
FF 01 86 00 00 00 00 00 79  ->  01 86 00 00 00 00 00 79
*******************************************************************************/
void CustomerZH_SetCommand(Content_t ctx,uint8_t dat)	//WS
{
	FlashCo2_t  flash = NULL;
	flash =  GetFlashCo2();
	uint8_t autoCali = 0;
//	if(flash->FlagSensorType == 2 || flash->FlagSensorType == 0)
//	{
		if(dat == 0x86)			//读取数据  主被动模式都返回数据
		{
			if(strUart1.RxdBuf[0] == 0x66){//标定零点 420
				CustomerWriteCo2Zero(ctx,ctx->co2con.Co2AveConOr,ctx->tempC.tempAve,420);
				Uart7_Rack();
			}
		  Uart1_SendDust3_Auto(ctx);
		}
		else if(dat == 0x87){//零点校准
			CustomerWriteCo2Zero(ctx,ctx->co2con.Co2AveConOr,ctx->tempC.tempAve,400);
		}
		else if(dat == 0x88){//修改背景值
			CustomerWriteCo2Bkv(ctx,(strUart1.RxdBuf[2]<<8) + strUart1.RxdBuf[3]);
		}
		else if(dat == 0x79){//开启关闭自动标定
			if(strUart1.RxdBuf[2] == 0xA0){//允许自动标定
				autoCali = 0;
			}
			else if(strUart1.RxdBuf[2] == 0x0){//不允许自动标定
				autoCali = 2;
			}
			Co2SetParm(ctx,autoCali,flash->AutoCaliCo2Cycle);
		}
		else if(dat == 0x99){//设置量程
			ctx->co2con.maxDustCo2 = (strUart1.RxdBuf[2] << 8) + strUart1.RxdBuf[3];
		}
}

/******************************************************************************
 * FunctionName : CustomerHW_SetCommand
 * Description  : 二氧化碳传感器浓度标定协议
 * Parameters   : NULL
 * Returns      : NULL
*******************************************************************************/
void CustomerCO2A_SetCommand(Content_t ctx,uint8_t dat)	//MD
{	
	if(strUart1.RxdBuf[1] == 0x04){
		Uart1_SendCo2APPM(ctx);
	}
	else if(strUart1.RxdBuf[1] == 0x05){
		Uart1_SetCo2AZero(ctx);
		CustomerWriteCo2Zero(ctx,ctx->co2con.Co2AveConOr,ctx->tempC.tempAve,400);
		
	}
}

/******************************************************************************
 * FunctionName : CustomerCO2S8_SetCommand
 * Description  : S8 协议 森尔
 * Parameters   : NULL
 * Returns      : NULL
									
*******************************************************************************/
void CustomerCO2S8_SetCommand(Content_t ctx,uint8_t dat)	//MD
{	
	static uint16_t backBuff = 0;
	if(strUart1.RxdBuf[1] == 0x04){
		Uart1_S8(ctx);
	}
	else if(strUart1.RxdBuf[1] == 0x03){
		if(strUart1.RxdBuf[3] == 0x1F)
			Uart1_S8_ABC(ctx);
		else if(strUart1.RxdBuf[3] == 0x00){
			Uart1_S8_Buff(ctx,backBuff);
		}
	}
	else if(strUart1.RxdBuf[1] == 0x06){//write
		if(strUart1.RxdBuf[3] == 0x1F)
			Uart1_SetCo2AutoCali(ctx);
		else if(strUart1.RxdBuf[3] == 0x00){
			backBuff = (strUart1.RxdBuf[4] << 8) + strUart1.RxdBuf[5];
		}
		else if(strUart1.RxdBuf[3] == 0x01 && strUart1.RxdBuf[4] == 0x7C){//0x7c 复位背景或者零点，这里统一使用重新标定操作
			CustomerWriteCo2Zero(ctx,ctx->co2con.Co2AveConOr,ctx->tempC.tempAve,400);
			
			if(strUart1.RxdBuf[5] == 0x06)
				backBuff = 0x0020;
			else if(strUart1.RxdBuf[5] == 0x07){
				backBuff = 0x0040;
			}
		}
		Uart1_S8_HR(ctx);
	}
}

void Uart1_SendDust6_Auto(Content_t ctx)	
{
		uint8_t  i = 0;
		uint8_t  Check_Sum = 0;
		uint8_t	 index =0;
		uint16_t TempConc=0;	
		
		strUart1.TxdBuf[index++] = 0x16;
		strUart1.TxdBuf[index++] = 0x05;
		strUart1.TxdBuf[index++] = 0x01;
	
		TempConc = (uint16_t)ctx->co2con.Co2AveFixCon; 
		strUart1.TxdBuf[index++] = TempConc>>8;
		strUart1.TxdBuf[index++] = TempConc&0xFF;
	
		strUart1.TxdBuf[index++] = 0;
		strUart1.TxdBuf[index++] = 0;
	
		
		for(i = 0; i < index; i++)
		{
				Check_Sum += strUart1.TxdBuf[i];
		}
		strUart1.TxdBuf[index++] = 256 - Check_Sum;
		
		Usart1Send(strUart1.TxdBuf, index);
}

void Uart1_SendDust7_Auto(Content_t ctx)	
{
		uint8_t  i = 0;
		uint8_t  Check_Sum = 0;
		uint8_t	 index =0;
		uint16_t TempNtc=0;	
		
		strUart1.TxdBuf[index++] = 0x16;
		strUart1.TxdBuf[index++] = 0x05;
		strUart1.TxdBuf[index++] = 0x01;
	
		TempNtc = (uint16_t)(ctx->tempC.tempAve + CALITEMPCOMPOFFSET); 
		strUart1.TxdBuf[index++] = TempNtc>>8;
		strUart1.TxdBuf[index++] = TempNtc&0xFF;
	
		strUart1.TxdBuf[index++] = 0;
		strUart1.TxdBuf[index++] = 0;
	
		
		for(i = 0; i < index; i++)
		{
				Check_Sum += strUart1.TxdBuf[i];
		}
		strUart1.TxdBuf[index++] = 256 - Check_Sum;
		
		Usart1Send(strUart1.TxdBuf, index);
}
/*

	Funtion：CustomerWriteCo2Zero
	brief:用户标定程序，外部程序
*/
void CustomerWriteCo2Bkv(Content_t ctx,unsigned short dat){
	FlashCo2_t  flash = NULL;
	flash =  GetFlashCo2();
	if(dat < 400 || dat > 1500 )//assert
		return;
	if(dat > ctx->co2con.Co2AveFixCon)
		flash->Co2Bkg = flash->Co2Bkg + dat - ctx->co2con.Co2AveFixCon;
	else
		flash->Co2Bkg = flash->Co2Bkg - (ctx->co2con.Co2AveFixCon - dat);
	FLASH_WRITE((uint32_t *)flash, sizeof(struct FlashCo2_T));
//	delay_ms(100);		//10
	FLASH_READ((uint32_t *)flash, sizeof(struct FlashCo2_T));
	
	ctx->Co2BkgUser = flash->Co2Bkg;
	
	Uart3_Rack();
}

static void Co2SetParm(Content_t ctx,uint8_t ifAutoCali,uint8_t caliCycle){
	FlashCo2_t  flash = NULL;
	flash =  GetFlashCo2();
	flash->AutoCaliCo2Flag = ifAutoCali;//strUart1.RxdBuf[2]; // 0 允许自动标定 2 取消自动标定
	flash->AutoCaliCo2Cycle = INITDAY * 24 * 3600;//strUart1.RxdBuf[3];
//	delay_ms(20);	
	FLASH_WRITE((uint32_t *)flash, sizeof(struct FlashCo2_T));
//	delay_ms(100);		//10
	FLASH_READ((uint32_t *)flash, sizeof(struct FlashCo2_T));
//	printf("AutoCaliCo2Flag = %d",flash->AutoCaliCo2Flag);
//	printf("AutoCaliCo2Cycle = %d",flash->AutoCaliCo2Cycle);
	Uart6_Rack();
}

void Uart1_SendCo2Version(Content_t ctx)		//四方 Co2 协议输出 +221015
{//16 11 0B 00 00 00 3B 00 00 00 3D 00 00 00 30 00 00 00 03 23 
		uint8_t  i = 0;
		uint8_t  Check_Sum = 0;
		uint8_t	 index =0;

		strUart1.TxdBuf[index++] = 0x16;
		strUart1.TxdBuf[index++] = 0x0C;
		strUart1.TxdBuf[index++] = 0x1E;

		strUart1.TxdBuf[index++] = 'C';
		strUart1.TxdBuf[index++] = 'O';
		strUart1.TxdBuf[index++] = '2';
		strUart1.TxdBuf[index++] = '0';
		strUart1.TxdBuf[index++] = '6';
		strUart1.TxdBuf[index++] = ' ';
		strUart1.TxdBuf[index++] = 1+0x30;
		strUart1.TxdBuf[index++] = 0+0x30;
		strUart1.TxdBuf[index++] = 0+0x30;
		strUart1.TxdBuf[index++] = 0+0x30;
		
		strUart1.TxdBuf[index++] = 0;//reserve
	
		
		for(i = 0; i < index; i++)
		{
				Check_Sum += strUart1.TxdBuf[i];
		}
		strUart1.TxdBuf[index++] = 256 - Check_Sum;
		
		Usart1Send(strUart1.TxdBuf, index);
}

void Uart1_SendCo2SNCode(Content_t ctx)		//四方 Co2 协议输出 +221015
{//16 11 0B 00 00 00 3B 00 00 00 3D 00 00 00 30 00 00 00 03 23 
		uint8_t  i = 0;
		uint8_t  Check_Sum = 0;
		uint8_t	 index =0;
//		uint16_t TempConc=0;	

		strUart1.TxdBuf[index++] = 0x16;
		strUart1.TxdBuf[index++] = 0x0B;
		strUart1.TxdBuf[index++] = 0x1F;

		strUart1.TxdBuf[index++] = SN1>>8;
		strUart1.TxdBuf[index++] = SN1;
		strUart1.TxdBuf[index++] = SN2>>8;
		strUart1.TxdBuf[index++] = (uint8_t)SN2;
		strUart1.TxdBuf[index++] = SN3>>8;
		strUart1.TxdBuf[index++] = (uint8_t)SN3;
		strUart1.TxdBuf[index++] = SN4>>8;
		strUart1.TxdBuf[index++] = (uint8_t)SN4;
		strUart1.TxdBuf[index++] = SN5>>8;
		strUart1.TxdBuf[index++] = (uint8_t)SN5;
		
		strUart1.TxdBuf[index++] = 0;//reserve
	
		
		for(i = 0; i < index; i++)
		{
				Check_Sum += strUart1.TxdBuf[i];
		}
		strUart1.TxdBuf[index++] = 256 - Check_Sum;
		
		Usart1Send(strUart1.TxdBuf, index);
}

void Uart1_SendCo2APPM(Content_t ctx)		
{
		uint8_t	 index =0;
		uint16_t TempConc=0;	
		
		strUart1.TxdBuf[index++] = 0x15;
		strUart1.TxdBuf[index++] = 0x04;
		strUart1.TxdBuf[index++] = 0x02;
	
		TempConc = (uint16_t)ctx->co2con.Co2AveFixCon; 
		strUart1.TxdBuf[index++] = TempConc>>8;
		strUart1.TxdBuf[index++] = TempConc&0xFF;
	
		TempConc = usMBCRC16(strUart1.TxdBuf,5);
		strUart1.TxdBuf[index++] = TempConc >> 8;
		strUart1.TxdBuf[index++] = TempConc;	
		
		Usart1Send(strUart1.TxdBuf, index);
}

void Uart1_SetCo2AZero(Content_t ctx)		
{
		uint8_t	 index =0;
		uint16_t TempConc=0;	
		
		strUart1.TxdBuf[index++] = 0x15;
		strUart1.TxdBuf[index++] = 0x05;
		strUart1.TxdBuf[index++] = 0x03;
		strUart1.TxdBuf[index++] = 0xEC;
	
		strUart1.TxdBuf[index++] = strUart1.RxdBuf[4];
		strUart1.TxdBuf[index++] = strUart1.RxdBuf[5];
	
		TempConc = usMBCRC16(strUart1.TxdBuf,5);
		strUart1.TxdBuf[index++] = TempConc >> 8;
		strUart1.TxdBuf[index++] = TempConc;	
		
		Usart1Send(strUart1.TxdBuf, index);
}


void Uart1_S8(Content_t ctx){
	uint8_t	 index =0;
	uint16_t TempConc=0;	
	char i = 0;
	union s8Data{
		struct dat{
			uint16_t MeterStatus;
			uint16_t AlarmStatus;
			uint16_t OutputStatus;
			uint16_t SpaceCo2;
		}s8dat;
		char data[8];
	};
	union s8Data s8;
	s8.s8dat.MeterStatus  = 0;
	s8.s8dat.AlarmStatus  = 0;
	s8.s8dat.OutputStatus = 0;
	s8.s8dat.SpaceCo2 = ctx->co2con.Co2AveFixCon;
	s8.data[6] = ctx->co2con.Co2AveFixCon >> 8;
	s8.data[7] = ctx->co2con.Co2AveFixCon;
	if(strUart1.RxdBuf[5] <=4 && strUart1.RxdBuf[3] <= 3){}
	else
		return;
	strUart1.TxdBuf[index++] = 0xFE;
	strUart1.TxdBuf[index++] = 0x04;
	strUart1.TxdBuf[index++] = strUart1.RxdBuf[5]*2;
	
	for(i = 0;i< strUart1.RxdBuf[5]*2;i++){
		strUart1.TxdBuf[index++] = s8.data[strUart1.RxdBuf[3]*2 + i];
	}

	TempConc = usMBCRC16(strUart1.TxdBuf,3+strUart1.RxdBuf[5]*2);
	strUart1.TxdBuf[index++] = TempConc >> 8;
	strUart1.TxdBuf[index++] = TempConc;

	Usart1Send(strUart1.TxdBuf, index);
}

void Uart1_S8_ABC(Content_t ctx){
	uint8_t	 index    = 0;
	uint16_t TempConc = 0;	
	FlashCo2_t  flash = NULL;
	flash =  GetFlashCo2();
	if(strUart1.RxdBuf[3] != 0x1F)
		return;
	strUart1.TxdBuf[index++] = 0xFE;
	strUart1.TxdBuf[index++] = 0x03;
	strUart1.TxdBuf[index++] = 0x02;
	
	TempConc = flash->AutoCaliCo2Cycle/3600;
	strUart1.TxdBuf[index++] = TempConc >> 8;
	strUart1.TxdBuf[index++] = TempConc;	
	
	TempConc = usMBCRC16(strUart1.TxdBuf,5);
	strUart1.TxdBuf[index++] = TempConc >> 8;
	strUart1.TxdBuf[index++] = TempConc;	
	
	Usart1Send(strUart1.TxdBuf, index);
	
}

void Uart1_S8_Buff(Content_t ctx,uint16_t buff){
	uint8_t         index =0;
	uint16_t TempConc=0;   
	strUart1.TxdBuf[index++] = 0xFE;
	strUart1.TxdBuf[index++] = 0x03;
	strUart1.TxdBuf[index++] = 0x02;
	TempConc = buff;
	strUart1.TxdBuf[index++] = TempConc >> 8;
	strUart1.TxdBuf[index++] = TempConc;    
	
	TempConc = usMBCRC16(strUart1.TxdBuf,5);
	strUart1.TxdBuf[index++] = TempConc >> 8;
	strUart1.TxdBuf[index++] = TempConc;        
	
	Usart1Send(strUart1.TxdBuf, index);
}

void Uart1_SetCo2AutoCali(Content_t ctx){    
	FlashCo2_t  flash = NULL;
	flash =  GetFlashCo2();
	if(strUart1.RxdBuf[3] != 0x1F)
			return;
	
	if(((strUart1.RxdBuf[4] << 8) + strUart1.RxdBuf[5]) != 0){
		flash->AutoCaliCo2Flag = 2;
	}
	else		
		flash->AutoCaliCo2Flag = 0;//strUart1.RxdBuf[2]; // 0 允许自动标定 2 允许自动标定
	flash->AutoCaliCo2Cycle = ((strUart1.RxdBuf[4] << 8) + strUart1.RxdBuf[5]) * 3600;
//	delay_ms(20);        
	FLASH_WRITE((uint32_t *)flash, sizeof(struct FlashCo2_T));
//	delay_ms(100);                //10
	FLASH_READ((uint32_t *)flash, sizeof(struct FlashCo2_T));
	Uart6_Rack();
}

void Uart1_S8_HR(Content_t ctx){
	uint8_t         index =0;
	uint16_t TempConc=0;   
	strUart1.TxdBuf[index++] = 0xFE;
	strUart1.TxdBuf[index++] = 0x06;
	strUart1.TxdBuf[index++] = strUart1.RxdBuf[2];
	strUart1.TxdBuf[index++] = strUart1.RxdBuf[3];
	
	strUart1.TxdBuf[index++] = strUart1.RxdBuf[4];
	strUart1.TxdBuf[index++] = strUart1.RxdBuf[5];;       
	
	TempConc = usMBCRC16(strUart1.TxdBuf,6);
	strUart1.TxdBuf[index++] = TempConc >> 8;
	strUart1.TxdBuf[index++] = TempConc;        
	
	Usart1Send(strUart1.TxdBuf, index);
}

/******************************************************************************
 * FunctionName : Uart3_Rack
 * Description  : HoneyWell 固定返回格式(只返回成功)
 * Parameters   : NULL
 * Returns      : NULL
*******************************************************************************/
void Uart3_Rack()		//
{
	strUart1.TxdBuf[0] = 0x16;
	strUart1.TxdBuf[1] = 0x01;	//	
	strUart1.TxdBuf[2] = 0x03;
	strUart1.TxdBuf[3] = 0xE6;	//

	Usart1Send(strUart1.TxdBuf, 4);
}


/******************************************************************************
 * FunctionName : Uart4_Rack
 * Description  : Co2 固定返回格式(只返回成功)
 * Parameters   : NULL
 * Returns      : NULL
*******************************************************************************/
void Uart5_Rack()		//
{	
	strUart1.TxdBuf[0] = 0xFF;
	strUart1.TxdBuf[1] = 0xFE;	//	
	strUart1.TxdBuf[2] = 0x02;
	strUart1.TxdBuf[3] = 0x01;	//
	strUart1.TxdBuf[4] = 0x01;//

	Usart1Send(strUart1.TxdBuf, 5);
}

/******************************************************************************
 * FunctionName : Uart6_Rack
 * Description  : Co2 固定返回格式(只返回成功)
 * Parameters   : NULL
 * Returns      : NULL
*******************************************************************************/
void Uart6_Rack()		//
{	
	strUart1.TxdBuf[0] = 0x16;
	strUart1.TxdBuf[1] = 0x01;	//	
	strUart1.TxdBuf[2] = 0x10;
	strUart1.TxdBuf[3] = 0xD9;	//

	Usart1Send(strUart1.TxdBuf, 4);
}

/******************************************************************************
 * FunctionName : Uart7_Rack
 * Description  : 炜盛协议，返回标定零点成功


[…truncated ~6050 tokens (14677 chars) — raise BridgeOptions.maxResultTokens, or call the tool with a narrower scope (filter, head, pagination)…]

trUart1.RxdBuf[4];
	Fdat.b.lh = strUart1.RxdBuf[5];
	Fdat.b.ll = strUart1.RxdBuf[6];
	a = Fdat.dat;
	
	ctx->K1Def = a;
	
	flash->Co2Zero = flash->Co2Zero;//(strUart1.RxdBuf[1] << 8) + strUart1.RxdBuf[2];
//	flash->Co2Bkg = 0;//重置用户零点		
	flash->K1Def = a;
  flash->K1Con = ctx->co2con.Co2AveFixCon;
	flash->FlagSensorCaliOK &= 0xf0;
	flash->FlagSensorCaliOK |= 0x01;
	FLASH_WRITE((uint32_t *)flash, sizeof(struct FlashCo2_T));
	FLASH_READ((uint32_t *)flash, sizeof(struct FlashCo2_T));
  ctx->K1Def = flash->K1Def;  
	ctx->K1Con = flash->K1Con;
	Uart3_Rack();
}
