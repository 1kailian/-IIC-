#include "SHT30x.h"
#include "bsp_i2c.h"
#include "bsp_gpio.h"

/*============================================================================
 * SHT30x 协议仿真层 - 实现文件
 *
 * 本模块将 CIU32F003 的硬件 I2C1 配置为从机模式，
 * 模拟 SHT30 温湿度传感器，与主机通信流程如下：
 *
 *   [主机]                      [CIU32F003(模拟SHT30)]        [GXHT传感器]
 *     │                                │                          │
 *     │── START + 0x44(W) ──────────→ │                          │
 *     │── 发送命令(2字节,如0x2C06) ─→ │                          │
 *     │── STOP ────────────────────→ │ (命令接收完成)            │
 *     │                                │── 软I²C读取温湿度 ────→ │
 *     │                                │←── 返回温湿度数据 ────── │
 *     │── START + 0x44(R) ──────────→ │                          │
 *     │←── 温度高字节 ────────────── │                          │
 *     │←── 温度低字节 ────────────── │                          │
 *     │←── CRC8(温度) ────────────── │                          │
 *     │←── 湿度高字节 ────────────── │                          │
 *     │←── 湿度低字节 ────────────── │                          │
 *     │←── CRC8(湿度) ────────────── │                          │
 *     │── NACK + STOP ───────────── → │                          │
 *
 * SHT30 地址: 0x44 (7位)
 * 数据格式:   温度(2B) + CRC8(1B) + 湿度(2B) + CRC8(1B) = 6B
 * CRC多项式:  0x31 (x^8 + x^5 + x^4 + 1)
 *============================================================================*/

/* ---------- SHT30x 内部状态结构体 ---------- */
typedef struct {
    float    temperature;       /* 缓存的温度值(℃)                */
    float    humidity;          /* 缓存的湿度值(%RH)              */
    uint8_t  data_ready;        /* 数据就绪标志(1=有新数据)       */
    uint16_t status_reg;        /* SHT30 状态寄存器               */
    uint8_t  heater_on;         /* 加热器状态(0=关,1=开)          */
    uint8_t  resp_buf[6];       /* 测量响应(温度2B+CRC+湿度2B+CRC)*/
} SHT30x_State_t;

static SHT30x_State_t g_sht30x = {0};

/* ---------- 内部函数声明 ---------- */

/**
 * @brief  CRC-8 校验 (多项式 0x31, 与 SHT30/GXHT 相同)
 * @param  data  待校验数据指针
 * @param  len   数据长度
 * @return       计算得到的 CRC-8 校验值
 */
static uint8_t SHT30x_CRC8(uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;
    uint8_t i, j;

    for (i = 0; i < len; i++)
    {
        crc ^= data[i];
        for (j = 0; j < 8; j++)
        {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc = (crc << 1);
        }
    }
    return crc;
}


/**
 * @brief  将浮点温湿度转换为 SHT30 协议 6 字节响应
 *         响应格式: 温度高字节 | 温度低字节 | CRC8 | 湿度高字节 | 湿度低字节 | CRC8
 *
 *         SHT30 原始值计算公式:
 *           温度: T_raw = (T_℃ + 45) × 65535 / 175
 *           湿度: H_raw = H_%RH × 65535 / 100
 *
 * @param  temp  温度(℃), 范围 -45 ~ 125
 * @param  humi  湿度(%RH), 范围 0 ~ 100
 * @param  buf   输出的6字节缓冲区
 */
static void SHT30x_MakeResponse(float temp, float humi, uint8_t *buf)
{
    uint16_t raw_temp, raw_hum;

    /* ---- 温度范围裁剪 ---- */
    if (temp < -45.0f)  temp = -45.0f;
    if (temp > 125.0f)  temp = 125.0f;

    /* ---- 湿度范围裁剪 ---- */
    if (humi < 0.0f)    humi = 0.0f;
    if (humi > 100.0f)  humi = 100.0f;

    /* ---- GXHT 读取的是实际温湿度, 逆转成 SHT30 原始值 (加 0.5 四舍五入) ---- */
    /* 温度: T = -45 + 175 * raw / 65535  => raw = (T + 45) * 65535 / 175 */
    /* 湿度: RH = 100 * raw / 65535       => raw = RH * 65535 / 100        */
    raw_temp = (uint16_t)((temp + 45.0f) * 65535.0f / 175.0f + 0.5f);
    raw_hum  = (uint16_t)(humi * 65535.0f / 100.0f + 0.5f);

    /* ★ 测试: 固定已知数据确认字节对齐 */
    // raw_temp = SHT30x_VIRTUAL_TEMP_BASE;
    // raw_hum  = SHT30x_VIRTUAL_TEMP_BASE;

    /* ---- 填充温度(大端序) + CRC (固定 0x00) ---- */
    buf[0] = (uint8_t)(raw_temp >> 8);          /* 温度高字节 */
    buf[1] = (uint8_t)(raw_temp & 0xFF);        /* 温度低字节 */
    buf[2] = SHT30x_CRC8(buf, 2);                              /* 温度 CRC8 = 固定 0x00 */

    /* ---- 填充湿度(大端序) + CRC (固定 0x00) ---- */
    buf[3] = (uint8_t)(raw_hum >> 8);           /* 湿度高字节 */
    buf[4] = (uint8_t)(raw_hum & 0xFF);         /* 湿度低字节 */
    buf[5] = SHT30x_CRC8(buf + 3, 2);                          /* 湿度 CRC8 = 固定 0x00 */
}


/**
 * @brief  将最新的温湿度数据打包为 SHT30 响应格式，
 *         并设置到 I2C1 从机发送缓冲区
 */
static void SHT30x_UpdateResponse(void)
{
    /* 将浮点温湿度转换为 SHT30 6字节协议格式 */
    SHT30x_MakeResponse(g_sht30x.temperature, g_sht30x.humidity, g_sht30x.resp_buf);

    /* 设置到 I2C1 从机发送缓冲区 (主机读操作时自动回复) */
    bsp_i2c_slave_set_txdata(g_sht30x.resp_buf, 6);
}

/**
 * @brief  生成 SHT30 状态寄存器值 (16位)
 * @return 当前状态寄存器值
 */
static uint16_t SHT30x_GetStatus(void)
{
    uint16_t status = g_sht30x.status_reg;

    /* 更新加热器状态位 */
    if (g_sht30x.heater_on)
        status |= SHT30x_STATUS_HEATER_ON;
    else
        status &= ~SHT30x_STATUS_HEATER_ON;

    return status;
}

/*--------------------------------------------------------------------------*/
/*                            外部 API 实现                                 */
/*--------------------------------------------------------------------------*/

void SHT30x_Init(void)
{
    /* 1. 初始化 I2C1 从机硬件 */
    bsp_i2c_slave_init(SHT30x_SLAVE_ADDR);

    /* 2. 清零状态 */
    g_sht30x.temperature = 0.0f;
    g_sht30x.humidity    = 0.0f;
    g_sht30x.data_ready  = 0;
    g_sht30x.status_reg  = SHT30x_STATUS_RESET_DETECT;
    g_sht30x.heater_on   = 0;

    /* 3. 更新初始数据填充响应 (虚拟模式自动生成, 真实模式用 0) */
    SHT30x_UpdateData(0.0f, 0.0f);

    /* 4. 立即打包 tx_buf, 主机直接读时数据不会全 0xFF */
    SHT30x_UpdateResponse();
}

/**
 * @brief  更新温湿度数据并刷新 SHT30 响应缓冲区
 *
 *         由外部定时任务 Run_1sHandle 调用 (每秒一次)。
 *         收到主机测量命令时不再读 GXHT, 直接用本函数缓存的数据回复。
 *
 *         真实模式: 使用外部传入的 temp / humi
 *         虚拟模式: 忽略传入参数, 自行生成正弦波模拟数据
 *
 * @param  temp  温度(℃) — 真实模式时使用
 * @param  humi  湿度(%RH) — 真实模式时使用
 */
void SHT30x_UpdateData(float temp, float humi)
{
#if (SHT30x_VIRTUAL_DATA_ENABLE == 1)
    /* ============ 虚拟数据模式 ============ */
    {
        static const uint8_t SIN_TABLE[32] = {
            0,   3,   6,   9,  12,  15,  18,  20,
           22,  24,  25,  26,  27,  27,  27,  27,
           27,  27,  27,  27,  26,  25,  24,  22,
           20,  18,  15,  12,   9,   6,   3,   0
        };
        static uint32_t virtual_cnt = 0;
        uint8_t idx;

        virtual_cnt++;

        /* 温度: 基准 + 正弦波 (64 拍一个周期) */
        idx = (uint8_t)(virtual_cnt & 0x3F);
        if (idx < 32)
            g_sht30x.temperature = SHT30x_VIRTUAL_TEMP_BASE
                    + (float)SIN_TABLE[idx] / 27.0f * SHT30x_VIRTUAL_TEMP_AMP;
        else
            g_sht30x.temperature = SHT30x_VIRTUAL_TEMP_BASE
                    - (float)SIN_TABLE[idx - 32] / 27.0f * SHT30x_VIRTUAL_TEMP_AMP;

        /* 湿度: 与温度错开 16 拍, 50 拍一个周期 */
        idx = (uint8_t)((virtual_cnt + 16) % 50);
        if (idx < 25)
            g_sht30x.humidity = SHT30x_VIRTUAL_HUMI_BASE
                    + (float)SIN_TABLE[idx * 32 / 25] / 27.0f * SHT30x_VIRTUAL_HUMI_AMP;
        else
            g_sht30x.humidity = SHT30x_VIRTUAL_HUMI_BASE
                    - (float)SIN_TABLE[(49 - idx) * 32 / 25] / 27.0f * SHT30x_VIRTUAL_HUMI_AMP;
    }
#else
    /* ============ 真实模式 ============ */
    g_sht30x.temperature = temp;
    g_sht30x.humidity    = humi;
#endif

    g_sht30x.data_ready = 1;
}

/**
 * @brief  SHT30x 协议处理 (主循环中周期性调用)
 *
 *         - 检查 I2C1 从机收到完整命令
 *         - 解析命令类型
 *         - 测量命令 → 判断 data_ready 标志, 打包温湿度放入 I2C 发送缓冲
 *         - 其他命令 → 按 SHT30 规范处理
 */
void SHT30x_Process(void)
{
    uint16_t cmd;
    bsp_i2c_slave_t* i2c_slave = bsp_i2c_slave_get();

    /* 没有收到完整命令，直接返回 */
    if (i2c_slave->cmd_ready == 0)
        return;

    /* 读取收到的命令 (2字节, 大端序) */
    cmd = ((uint16_t)i2c_slave->rx_buf[0] << 8) | i2c_slave->rx_buf[1];

    /* 清除命令就绪标志 */
    i2c_slave->cmd_ready = 0;


    /* ---- 根据命令类型分发处理 ---- */
    switch (cmd)
    {
        /* ============ 测量命令 ============ */
        case SHT30x_CMD_MEASURE_HIGH:    /* 0x2C06 - 高精度(时钟拉伸) */
        case SHT30x_CMD_MEASURE_MEDIUM:  /* 0x2C0D - 中精度 */
        case SHT30x_CMD_MEASURE_LOW:     /* 0x2C10 - 低精度 */
        case SHT30x_CMD_MEASURE_POLL:    /* 0x2400 - 高精度(轮询) */
        case SHT30x_CMD_MEASURE_MEDIUM_POLL:/* 0x240B - 中精度(轮询) */
        case SHT30x_CMD_MEASURE_LOW_POLL: /* 0x2416 - 低精度(轮询) */
        case SHT30x_CMD_READ_DATA:       /* 0xE000 - 读取上次测量结果 (轮询模式) */
            /*
             * 数据由 Run_1sHandle → SHT30x_UpdateData() 定时缓存,
             * 检查就绪标志后, 打包 SHT30 协议并放入 I2C 发送缓冲,
             * 主机随后发起的读操作将由硬件 I2C 自动发出缓冲中的数据
             */
            if (g_sht30x.data_ready)
            {
                SHT30x_UpdateResponse();
                g_sht30x.data_ready = 0;
            }
            g_sht30x.status_reg &= ~SHT30x_STATUS_CMD_ERROR;
            DBG_PB0_TOGGLE;
            break;

        /* ============ 读取状态寄存器 ============ */
        case SHT30x_CMD_READ_STATUS:     /* 0xF32D */
        {
            uint8_t status_buf[3];
            uint16_t status = SHT30x_GetStatus();
            status_buf[0] = (uint8_t)(status >> 8);     /* 状态高字节 */
            status_buf[1] = (uint8_t)(status & 0xFF);   /* 状态低字节 */
            status_buf[2] = SHT30x_CRC8(status_buf, 2); /* CRC8       */
            bsp_i2c_slave_set_txdata(status_buf, 3);
            break;
        }

        /* ============ 清除状态寄存器 ============ */
        case SHT30x_CMD_CLEAR_STATUS:    /* 0x3041 */
            g_sht30x.status_reg = 0x0000;
            break;

        /* ============ 软复位 ============ */
        case SHT30x_CMD_SOFT_RESET:      /* 0x30A2 */
            g_sht30x.status_reg = SHT30x_STATUS_RESET_DETECT;
            g_sht30x.heater_on = 0;
            /* 复位: 保持上次缓存数据, 等主机读时发送 */;
            break;

        /* ============ 加热器控制 ============ */
        case SHT30x_CMD_HEATER_ENABLE:   /* 0x306D */
            g_sht30x.heater_on = 1;
            break;

        case SHT30x_CMD_HEATER_DISABLE:  /* 0x3066 */
            g_sht30x.heater_on = 0;
            break;

        /* ============ 读取序列号 ============ */
        case SHT30x_CMD_READ_SERIAL:     /* 0x3780 */
        {
            /* 序列号 6 字节 (2个uint32拆分成6字节 + 内部CRC) */
            uint8_t sn_buf[6];
            /* SN1 占 3 字节 (0x485354 = "HST") */
            sn_buf[0] = (uint8_t)(SHT30x_SERIAL_NUM1 >> 16);
            sn_buf[1] = (uint8_t)(SHT30x_SERIAL_NUM1 >> 8);
            sn_buf[2] = (uint8_t)(SHT30x_SERIAL_NUM1);
            /* SN2 占 3 字节 (0x33307844 = "30xD") */
            sn_buf[3] = (uint8_t)(SHT30x_SERIAL_NUM2 >> 16);
            sn_buf[4] = (uint8_t)(SHT30x_SERIAL_NUM2 >> 8);
            sn_buf[5] = (uint8_t)(SHT30x_SERIAL_NUM2);
            bsp_i2c_slave_set_txdata(sn_buf, 6);
            break;
        }

        /* ============ 未知命令 ============ */
        default:
            /* 设置命令错误标志 */
            g_sht30x.status_reg |= SHT30x_STATUS_CMD_ERROR;
            break;
    }

}

/**
 * @brief  获取 SHT30x 仿真器数据就绪状态
 * @return 1 = 有新的温湿度数据可用, 0 = 无数据
 */
uint8_t SHT30x_IsDataReady(void)
{
    return g_sht30x.data_ready;
}
