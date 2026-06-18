/*
 * @Author: ckl kailianchenxzt1314@gmail.com
 * @Date: 2026-06-13 10:24:39
 * @LastEditors: ckl kailianchenxzt1314@gmail.com
 * @LastEditTime: 2026-06-18 12:02:07
 * @FilePath: \爱屋适温湿度转接板\HT_CIU32 - 8p - 爱屋适SHT3X转接板\BSP\bsp_i2c.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
/*
 * 软件 I2C 从机 — EXTI 双中断逐 bit 状态机
 *
 * SCL 上升沿: 采样数据 / 处理 ACK / 加载发送字节
 * SCL 下降沿: 驱动数据 / 驱动 ACK / bit 计数
 * SDA 上升沿: STOP
 * SDA 下降沿: START
 */

#include "bsp_i2c.h"

#define SCL_PORT  GPIOA
#define SCL_PIN   GPIO_PIN_2
#define SCL_EXTI  EXTI_LINE_GPIO_PIN2
#define SDA_PORT  GPIOB
#define SDA_PIN   GPIO_PIN_6
#define SDA_EXTI  EXTI_LINE_GPIO_PIN6

#define SCL_R()  std_gpio_get_input_pin(SCL_PORT, SCL_PIN)
#define SDA_R()  std_gpio_get_input_pin(SDA_PORT, SDA_PIN)
#define SDA_1()  std_gpio_set_pin(SDA_PORT, SDA_PIN)
#define SDA_0()  std_gpio_reset_pin(SDA_PORT, SDA_PIN)

static volatile bsp_i2c_slave_t g = { .cmd_ready = 0 };
static uint8_t last_scl = 1; // 用于记录上一次确认的 SCL 电平，防止抖动

static void gpio_init(void);
static void exti_init(void);

void bsp_i2c_slave_init(uint32_t dev_addr)
{
//    memset(&g, 0, sizeof(g));
    g.dev_addr = (uint8_t)(dev_addr >> 1);
    g.st = I2C1_SLAVE_IDLE;
    gpio_init();
    exti_init();
}

bsp_i2c_slave_t *bsp_i2c_slave_get(void) { return &g; }

void bsp_i2c_slave_set_txdata(uint8_t *d, uint8_t n)
{
    uint8_t i;
    // 优化：只在总线空闲时才更新缓冲区，避免传输过程中修改导致数据错乱
    // 调用方应确保在 cmd_ready 触发后且总线空闲时调用此函数
    if (g.st == I2C1_SLAVE_IDLE) {
        for (i = 0; i < n && i < I2C1_TX_BUF_SIZE; i++)
            g.tx_buf[i] = d[i];
        g.tx_len = i;
        g.tx_idx = 0;
    }
}

void bsp_i2c_slave_reset_tx(void) { 
    g.tx_idx = 0; 
    g.tx_len = 0; 
}
void bsp_i2c1_diag_busy(void) {}

static void gpio_init(void)
{
    std_gpio_init_t c = {0};
    std_rcc_gpio_clk_enable(RCC_PERIPH_CLK_GPIOA | RCC_PERIPH_CLK_GPIOB);

    c.pin = SCL_PIN; 
    c.mode = GPIO_MODE_INPUT; 
    c.pull = GPIO_PULLUP;
    std_gpio_init(SCL_PORT, &c);

    c.pin = SDA_PIN; 
    c.mode = GPIO_MODE_OUTPUT; 
    c.pull = GPIO_PULLUP;
    c.output_type = GPIO_OUTPUT_OPENDRAIN;
    std_gpio_init(SDA_PORT, &c);
    SDA_1();
}

static void exti_init(void)
{
    std_exti_init_t e = {0};

    e.line_id = SDA_EXTI; 
    e.mode = EXTI_MODE_INTERRUPT;
    e.trigger = EXTI_TRIGGER_RISING_FALLING; 
    e.gpio_id = EXTI_GPIOB;
    std_exti_init(&e);

    e.line_id = SCL_EXTI; 
    e.mode = EXTI_MODE_INTERRUPT;
    e.trigger = EXTI_TRIGGER_RISING_FALLING; 
    e.gpio_id = EXTI_GPIOA;
    std_exti_init(&e);

    NVIC_SetPriority(EXTI4_7_IRQn, 0U);
    NVIC_EnableIRQ(EXTI4_7_IRQn);
    NVIC_SetPriority(EXTI2_3_IRQn, 0U); 
    NVIC_EnableIRQ(EXTI2_3_IRQn);

    std_exti_interrupt_enable(SDA_EXTI);
    std_exti_interrupt_enable(SCL_EXTI);
}

/* ======================== SDA EXTI ======================== */
void EXTI4_7_IRQHandler(void)
{
    uint8_t scl = SCL_R(), sda = SDA_R();
    std_exti_clear_pending(SDA_EXTI);

    if (scl == 0) return;

    // 核心修复：只有在总线空闲或等待地址时才检测 START/STOP
    // 防止数据传输途中由于中断延迟将普通数据翻转误认为 STOP 信号
    if (g.st != I2C1_SLAVE_IDLE && g.st != I2C1_SLAVE_ADDR_RX && g.st != I2C1_SLAVE_DATA_RX) {
        return;
    }

    if (sda == 0) // SDA下降沿: START
    {
        if(scl == 1) //SCL为1时，SDA下降 == START
        {
            /* Repeated START: 上一次传输未发STOP就收到新START */
            if (g.st != I2C1_SLAVE_IDLE)
            {
                if (g.rx_idx > 0)
                    g.cmd_ready = 1;
            }
            g.st = I2C1_SLAVE_ADDR_RX;
            g.bit_cnt = 0;
            g.shift = 0;
            g.rx_idx = 0;
            g.tx_idx = 0;
        }
    }
    else // SDA上升沿: STOP
    {
       if(scl == 1) //SCL为1时，SDA上升 == STOP
        {
            if (g.rx_idx > 0) 
                g.cmd_ready = 1;
            g.st = I2C1_SLAVE_IDLE;
        }
    }
}

/* ======================== SCL EXTI ======================== */
void EXTI2_3_IRQHandler(void)
{
    uint8_t scl = SCL_R();
    std_exti_clear_pending(SCL_EXTI);

    // 防抖：拦截硬件抖动产生的多余中断
    if (scl == last_scl) return;
    last_scl = scl;

    if (g.st == I2C1_SLAVE_IDLE) return;

    if (scl) //SCL上升沿 SDA提前准备数据
    {
        switch (g.st)
        {
        case I2C1_SLAVE_ADDR_RX:
            g.shift <<= 1;
            g.shift |= (uint8_t)SDA_R();
            g.bit_cnt++;
            if (g.bit_cnt == 8)
            {
                g.addr_byte = g.shift;
                g.shift = 0;
            }
            break;
        case I2C1_SLAVE_DATA_RX:
            g.shift <<= 1;
            g.shift |= (uint8_t)SDA_R();
            g.bit_cnt++;
            if (g.bit_cnt == 8)
            {
                if (g.rx_idx < I2C1_RX_BUF_SIZE)
                    g.rx_buf[g.rx_idx++] = g.shift;
                g.st = I2C1_SLAVE_DATA_RX_ACK;
                g.bit_cnt = 0; 
                g.shift = 0;
            }
            break;

        case I2C1_SLAVE_ADDR_ACKED:
            if (g.rw)
            {
                if (g.tx_idx < g.tx_len)
                    g.shift = g.tx_buf[g.tx_idx++];
                else
                    g.shift = 0xFF;
            } 
            g.st = I2C1_SLAVE_DATA_PREP;
            break;

        case I2C1_SLAVE_DATA_RX_ACK:
            g.st = I2C1_SLAVE_DATA_RX;
            break;

        case I2C1_SLAVE_TX_ACK_WAIT:
            if (!SDA_R())  // 主机ACK
            {
                if (g.tx_idx < g.tx_len)
                    g.shift = g.tx_buf[g.tx_idx++];
                else
                    g.shift = 0xFF;
                g.bit_cnt = 0;
                g.st = I2C1_SLAVE_DATA_PREP;
            }
            else  // 主机NAK
            {
                g.tx_idx = 0;
                g.shift = 0;
                g.st = I2C1_SLAVE_IDLE;
            }
            break;

        default: 
            break;
        }
    }
    else //SCL下降沿,SCL处于低电平，SDA允许变化
    {
        switch (g.st)
        {
        case I2C1_SLAVE_ADDR_RX:
            if (g.bit_cnt == 8) //刚接收完地址字节
            {
                if ((g.addr_byte >> 1) == g.dev_addr)
                {
                    g.rw = g.addr_byte & 0x01; // 0=写,1=读
                    SDA_0(); //拉低SDA,应答
                    if (g.rw) // 读操作: ACK下降沿立即加载第一个字节并驱动首个bit
                    {
                        if (g.tx_idx < g.tx_len)
                            g.shift = g.tx_buf[g.tx_idx++];
                        else
                            g.shift = 0xFF;
                        g.st = I2C1_SLAVE_DATA_PREP;
                    }
                    else // 写操作
                    {
                        g.shift = 0;
                        g.st = I2C1_SLAVE_ADDR_ACKED;
                    }
                }
                else{
                    g.st = I2C1_SLAVE_IDLE;
                }
                g.bit_cnt = 0;
            }
            break;

        case I2C1_SLAVE_DATA_PREP:
            if (g.rw) // 读操作: 主机要从从机读数据, 发送数据
            {
                if (g.shift & 0x80) 
                    SDA_1(); 
                else 
                    SDA_0();
                g.shift <<= 1;
                g.bit_cnt++;
                if (g.bit_cnt == 8)
                {
                    g.st = I2C1_SLAVE_TX_DONE;
                    g.bit_cnt = 0;
                }
            }
            else
            {
                SDA_1();
                g.st = I2C1_SLAVE_DATA_RX;
            }
            break;

        case I2C1_SLAVE_DATA_RX_ACK:
            SDA_0(); //拉低SDA,应答
            g.st = I2C1_SLAVE_DATA_PREP;
            break;

        case I2C1_SLAVE_TX_DONE:
            SDA_1();  // 第9个SCL下降沿释放SDA，让主机驱动ACK
            g.st = I2C1_SLAVE_TX_ACK_WAIT;
            break;

        default: break;
        }
    }
}
