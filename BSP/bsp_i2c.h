/*
 * @Author: ReasonIX
 * @Description: 软件 IO 口模拟 I2C 从机驱动
 *               使用 EXTI 中断驱动逐 bit 状态机
 *               SCL=PA2, SDA=PB6 (与原硬件 I2C1 引脚相同)
 */

#ifndef _BSP_I2C_H
#define _BSP_I2C_H

#include "main.h"


/* I2C 从机状态 */
typedef enum {
    I2C1_SLAVE_IDLE,            /* 空闲 */
    I2C1_SLAVE_ADDR_RX,         /* 接收地址 */
    I2C1_SLAVE_ADDR_ACKED,      /* 地址匹配 / ACK完成 */
    I2C1_SLAVE_DATA_PREP,       /* 准备数据 */
    I2C1_SLAVE_DATA_RX,         /* 接收数据 */
    I2C1_SLAVE_DATA_RX_ACK,     /* 接收应答 */
    I2C1_SLAVE_TX_DONE,         /* 发送完成 */
    I2C1_SLAVE_TX_ACK_WAIT,     /* 等待主机应答 */
} I2C1_SlaveState;

/* I2C1 从机缓冲区 */
#define I2C1_RX_BUF_SIZE    8
#define I2C1_TX_BUF_SIZE    8

typedef struct {
    volatile uint8_t rx_buf[I2C1_RX_BUF_SIZE];
    volatile uint8_t rx_idx;
    volatile uint8_t rx_len;
    volatile uint8_t tx_buf[I2C1_TX_BUF_SIZE];
    volatile uint8_t tx_idx;
    volatile uint8_t tx_len;
    volatile uint8_t cmd_ready;
    volatile uint8_t repeated_start;
    volatile uint16_t last_cmd;

    /* 软件 I2C 状态机 */
    volatile I2C1_SlaveState  st;               /* 状态 (I2C1_SLAVE_xxx) */
    uint8_t           bit_cnt;
    uint8_t           shift;
    uint8_t           rw;
    uint8_t           addr_byte;
    uint8_t           dev_addr;
} bsp_i2c_slave_t;


/* API */
void bsp_i2c_slave_init(uint32_t dev_address);
void bsp_i2c_slave_set_txdata(uint8_t *data, uint8_t len);
void bsp_i2c_slave_reset_tx(void);
void bsp_i2c1_diag_busy(void);

bsp_i2c_slave_t *bsp_i2c_slave_get(void);


#endif
