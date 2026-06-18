#include "bsp_flash.h"

uint8_t conv_buff[128];		


/**
  * @brief  FLASH 存储器的扇区擦除
  *
  * @retval None
  */
static void FLASH_PageErase(uint32_t PageAddress)
{
      if (STD_OK != std_flash_erase(FLASH_MODE_PAGE_ERASE, PageAddress))
    {
        /* 擦除失败，可添加自定义错误处理 */
        while(1);
    }
}

/**
  * @brief  写入
  *
  * @retval None
  */
static void FLASH_Program(uint32_t Address, uint32_t * DataAddress, uint8_t Len)
{
		uint32_t i = 0;
    uint32_t dest = Address;
    uint32_t *src = DataAddress;
    uint16_t word_num = Len / 4; 																 // 计算需要编程的字个数（Len需为4的倍数）
    uint32_t primask_bit = __get_PRIMASK();   									 // 保存中断状态
    __disable_irq(); 																						 // 禁用全局中断（防止编程被打断，与原代码一致）
    for (i = 0; i < word_num; i++)   													   /* 遍历编程每个32位字（与官方示例的字编程逻辑一致） */
    {
        if (STD_OK != std_flash_word_program(dest, *src))        /* 调用CIU32F003标准Flash字编程接口 */
        {																			
            __enable_irq();																		   /* 编程失败，可添加自定义错误处理 */
            while(1);
        }
        if (*(uint32_t *)dest != *src)  										  	 /* 校验编程数据（可选，与官方示例一致） */
        {																														
            __enable_irq();																			 /* 校验失败，可添加自定义错误处理 */
            while(1);
        }
        src++;
        dest += 4;  // 地址偏移4字节（一个字）
    }
    __set_PRIMASK(primask_bit); 															   // 恢复中断状态（与原代码一致）
    __enable_irq();             																 // 使能全局中断（与原代码一致）
}

FLASH_FLAG FLASH_STATUS;
uint8_t FLASH_WRITE(uint32_t *memory_data, uint16_t size)
{
 
  FLASH_STATUS = 	FLASH_WRITE_OK;
  std_flash_unlock();
  FLASH_PageErase(ADDRESS);
  FLASH_Program(ADDRESS,(uint32_t *)memory_data,size);
  std_flash_lock();

  return FLASH_STATUS;
}


uint8_t FLASH_READ(uint32_t *memory_data, uint16_t len)
{
    FLASH_STATUS = 	FLASH_READ_OK;
		memcpy((uint32_t *)conv_buff,(uint32_t*)ADDRESS,len);   //把数据先读到缓冲区
	  memcpy(memory_data,(uint32_t *)conv_buff,len);		
    return FLASH_STATUS;
}





