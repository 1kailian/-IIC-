#ifndef _BSP_FLASH_
#define _BSP_FLASH_
#include "main.h"


#define ADDRESS     0x00005E00
typedef enum
{
    FLASH_WRITE_OK = 1,
    FLASH_WRIKE_NO = 0,
    FLASH_READ_OK = 1,
    FLASH_READ_NO = 0
} FLASH_FLAG ;


#pragma pack(4) 
typedef struct FlashCo2_T
{
	uint32_t sum;
	uint8_t  AutoCaliCo2Flag;//是否允许自动标定 // 0 允许自动标定 2 取消自动标定
	uint16_t AutoCaliCo2Cnt ;//自动标定的次数记录	
	uint32_t AutoCaliCo2Cycle;//自动标定的时间记录 uint second
	uint32_t Co2Zero;//标定房标定零点值
	uint32_t Co2ZeroUser;//自动标定零点 & 用户标定零点保留值
	uint16_t Co2Bkg;
	uint8_t  FlagSensorType;		//
	uint8_t  FlagSensorCaliOK;	

	uint16_t TempStd;//标定时候的参考温度
	uint16_t TempCo2;//标定时候的 Co2 温度
	uint16_t Version;
	uint16_t CaliData;
	uint8_t  errCode;
	uint32_t reserved1;
	uint16_t reserved2;
	uint16_t reserved3;
	uint16_t reserved4;
	uint16_t reserved5;
	uint16_t reserved6;
	uint16_t reserved7;
	
	uint16_t  K1Con;//标定K1点时浓度值
	uint16_t  K2Con;//标定K2点时浓度值
	float     Def;//K2标定系数
	float     K1Def;//K1一号系数
	float    TCDef;//温补系数
}*FlashCo2_t;
#pragma pack() 

void FLASH_PageErase(uint32_t pageAddress);
extern FlashCo2_t GetFlashCo2(void);
uint8_t FLASH_WRITE(uint32_t *memory_data, uint16_t size);
uint8_t FLASH_READ(uint32_t *memory_data, uint16_t n);


#endif 



