/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2026-06-04 16:10:52
 * @LastEditors: ckl kailianchenxzt1314@gmail.com
 * @LastEditTime: 2026-06-18 11:20:50
 * @FilePath: \HT_CIU32 - 8p - 兼容炜盛协议_硬件IIC\User\SHT30x.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __SHT30X_H_
#define __SHT30X_H_

#include "main.h"

/*============================================================================
 * SHT30x 协议仿真层
 *
 * 功能：使用硬件 I2C1 模拟 SHT30 温湿度传感器
 *       - 主机通过 I2C1 发送 SHT30 命令（地址 0x44）
 *       - 本模块解析命令后，通过软 I²C 读取 GXHT3x/4x 传感器
 *       - 按 SHT30 协议格式（6字节：温度+CRC+湿度+CRC）回复
 *============================================================================*/

/* ---------- 配置选项 ---------- */
#define SHT30x_VIRTUAL_DATA_ENABLE  0      /* 启用虚拟数据模式(不读真实传感器) */
#if (SHT30x_VIRTUAL_DATA_ENABLE == 1)
    #define SHT30x_VIRTUAL_TEMP_BASE  25.0f    /* 虚拟温度基准值(℃)   */
    #define SHT30x_VIRTUAL_TEMP_AMP    3.0f    /* 虚拟温度变化幅度(℃) */
    #define SHT30x_VIRTUAL_HUMI_BASE  50.0f    /* 虚拟湿度基准值(%RH)  */
    #define SHT30x_VIRTUAL_HUMI_AMP    5.0f    /* 虚拟湿度变化幅度(%RH)*/
#endif


typedef enum {
    SHT30x_CMD_MEASURE_HIGH         =  0x2C06,   /* 高精度测量(时钟拉伸模式)        */
    SHT30x_CMD_MEASURE_MEDIUM       =  0x2C0D,   /* 中精度测量(时钟拉伸模式)        */
    SHT30x_CMD_MEASURE_LOW          =  0x2C10,   /* 低精度测量(时钟拉伸模式)        */
    SHT30x_CMD_MEASURE_POLL         =  0x2400,   /* 高精度测量(轮询模式)            */
    SHT30x_CMD_MEASURE_MEDIUM_POLL  =  0x240B,   /* 中精度测量(轮询模式)            */
    SHT30x_CMD_MEASURE_LOW_POLL     =  0x2416,   /* 低精度测量(轮询模式)            */
    SHT30x_CMD_READ_DATA            =  0xE000,   /* 读取测量结果                    */

    SHT30x_CMD_READ_STATUS          =  0xF32D,   /* 读取状态寄存器              */
    SHT30x_CMD_CLEAR_STATUS         =  0x3041,   /* 清除状态寄存器              */
    SHT30x_CMD_SOFT_RESET           =  0x30A2,   /* 软复位                      */
    SHT30x_CMD_HEATER_ENABLE        =  0x306D,   /* 开启加热器                  */
    SHT30x_CMD_HEATER_DISABLE       =  0x3066,   /* 关闭加热器                  */
    SHT30x_CMD_READ_SERIAL          =  0x3780    /* 读取序列号                  */  
}SHT30X_CMD_T;

/* ---------- SHT30 状态寄存器位定义 ---------- */
#define SHT30x_STATUS_ALERT_PENDING (1 << 15) /* 报警挂起 */
#define SHT30x_STATUS_HEATER_ON     (1 << 13) /* 加热器开启 */
#define SHT30x_STATUS_HUM_ALERT     (1 << 11) /* 湿度报警 */
#define SHT30x_STATUS_TEMP_ALERT    (1 << 10) /* 温度报警 */
#define SHT30x_STATUS_RESET_DETECT  (1 << 4)  /* 上一次复位检测 */
#define SHT30x_STATUS_CMD_ERROR     (1 << 1)  /* 命令错误 */

/* ---------- SHT30 默认序列号 ---------- */
#define SHT30x_SERIAL_NUM1  0x485354   /* "HST" */
#define SHT30x_SERIAL_NUM2  0x33307844 /* "30xD" */

/* SHT30 从机设备地址 (SHT30 7位地址) */
#define SHT30x_SLAVE_ADDR     (0x44 << 1)
#define SHT30x_SLAVE_ADDR_ALT (0x45 << 1) /* 备用地址, 取决于硬件连接 */

/* ---------- API 函数 ---------- */

/**
 * @brief  SHT30x 仿真层初始化
 *         - 初始化 I2C1 从机（地址 0x44）
 *         - 清零内部状态
 * @note   在 main() 中调用，位于 GXHT4x_GPIO_INIT() 之后
 */
void SHT30x_Init(void);

/**
 * @brief  更新温湿度数据并刷新 SHT30 响应缓冲区
 *         由外部定时任务 (Run_1sHandle) 在读取 GXHT 后调用
 *         虚拟模式下忽略传入值, 自行生成模拟数据
 *
 * @param  temp  温度(℃)
 * @param  humi  湿度(%RH)
 */
void SHT30x_UpdateData(float temp, float humi);

/**
 * @brief  SHT30x 协议处理（需在 app_main 主循环中周期性调用）
 *         - 检查是否收到完整 SHT30 命令
 *         - 解析命令类型, 用缓存数据直接回复
 */
void SHT30x_Process(void);

/**
 * @brief  获取 SHT30 仿真器当前状态（调试用）
 * @return 1 = 上次测量成功, 0 = 未就绪或错误
 */
uint8_t SHT30x_IsDataReady(void);

#endif /* __SHT30X_H_ */
