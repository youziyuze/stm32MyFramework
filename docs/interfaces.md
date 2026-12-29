# 接口与工作方式说明

## 1. 通用约定

所有可能失败的接口统一返回：

```c
typedef enum
{
    BSP_OK = 0,
    BSP_ERR_PARAM,
    BSP_ERR_NOT_INIT,
    BSP_ERR_TIMEOUT,
    BSP_ERR_BUSY,
    BSP_ERR_IO,
    BSP_ERR_DATA,
    BSP_ERR_EMPTY,
    BSP_ERR_FULL,
    BSP_ERR_UNSUPPORTED
} bsp_err_t;
```

HAL 返回值映射：

```text
HAL_OK      → BSP_OK
HAL_ERROR   → BSP_ERR_IO
HAL_BUSY    → BSP_ERR_BUSY
HAL_TIMEOUT → BSP_ERR_TIMEOUT
```

## 2. 日志接口

```text
bsp/common/inc/bsp_log.h
```

```c
void bsp_log_info(const char *tag, const char *message);
void bsp_log_error(const char *tag,
                   bsp_err_t err,
                   const char *file,
                   uint32_t line);
```

宏：

```c
BSP_LOG_ERROR("APP", err);
```

日志格式：

```text
[TAG] message
[TAG] BSP_ERR_TIMEOUT file.c:42
```

适用场景：

```text
INFO：启动、周期状态、调试信息
ERROR：初始化失败、通信失败、数据校验失败
```

日志通过阻塞 UART 输出，不能在中断中调用。

## 3. Tick 接口

```c
bsp_err_t bsp_tick_init(void);
uint32_t bsp_tick_get(void);
```

实现：

```text
F1：TIM3 1 ms
F4：TIM6 1 ms
```

适用场景：

```text
周期调度
通信超时计时
灰度数据超时判断
```

## 4. UART 接口

```c
bsp_err_t bsp_uart_write(const uint8_t *data, size_t len);
bsp_err_t bsp_uart2_start_receive(void);
uint16_t bsp_uart2_read(uint8_t *data, uint16_t max_len);
```

### F1

```text
bsp_uart_write：USART1 阻塞发送
bsp_uart2_start_receive：USART2 中断接收启动
bsp_uart2_read：从 USART2 环形缓冲区取数据
```

### F4

```text
bsp_uart_write：USART6 阻塞发送
bsp_uart2_start_receive：返回 BSP_ERR_UNSUPPORTED
bsp_uart2_read：返回 0
```

### 方式与适用场景

| 方式 | 实现 | 适用场景 |
|---|---|---|
| 阻塞发送 | F1 USART1 / F4 USART6 | 日志、短报文、初始化输出 |
| 中断接收 | F1 USART2 | 灰度传感器、持续数据流 |

当前没有实现 UART DMA。

## 5. CAN 接口

```c
bsp_err_t bsp_can_init(void);

bsp_err_t bsp_can_send(uint32_t std_id,
                       const uint8_t *data,
                       uint8_t len);

bsp_err_t bsp_can_send_blocking(uint32_t std_id,
                                const uint8_t *data,
                                uint8_t len,
                                uint32_t timeout);

bsp_err_t bsp_can_receive(uint32_t *std_id,
                          uint8_t *data,
                          uint8_t *len);

bsp_err_t bsp_can_read_received(uint32_t *std_id,
                                uint8_t *data,
                                uint8_t *len);

uint8_t bsp_can_rx_available(void);
```

实现：

```text
阻塞发送：等待发送邮箱空
中断接收：RX FIFO0 中断写入 16 帧队列
```

适用场景：

```text
阻塞发送：初始化、低频控制帧
中断接收：电机反馈和实时 CAN 数据
```

发送失败会返回：

```text
BSP_ERR_PARAM
BSP_ERR_NOT_INIT
BSP_ERR_BUSY
BSP_ERR_TIMEOUT
BSP_ERR_IO
```

## 6. I2C 接口

```c
bsp_err_t bsp_i2c_write(...);
bsp_err_t bsp_i2c_read(...);
bsp_err_t bsp_i2c_mem_write(...);
bsp_err_t bsp_i2c_mem_read(...);

bsp_err_t bsp_i2c_write_it(...);
bsp_err_t bsp_i2c_read_it(...);
bsp_err_t bsp_i2c_mem_write_it(...);
bsp_err_t bsp_i2c_mem_read_it(...);

uint8_t bsp_i2c_is_busy(void);
bsp_err_t bsp_i2c_get_last_status(void);
```

实现：

```text
阻塞读写：SSD1306 OLED 刷新
中断读写：异步总线访问
```

适用场景：

```text
阻塞：OLED 128x64 刷新，代码简单
中断：不希望主循环等待短传输
```

## 7. SPI 接口

```c
bsp_err_t bsp_spi_init(void);

bsp_err_t bsp_spi_transmit(...);
bsp_err_t bsp_spi_receive(...);
bsp_err_t bsp_spi_transmit_receive(...);

bsp_err_t bsp_spi_transmit_dma(...);
bsp_err_t bsp_spi_transmit_receive_dma(...);
```

实现：

```text
阻塞：短帧、调试
DMA：较长数据，降低 CPU 占用
```

F1 SPI 配置：

```text
SPI1：4.5 MHz
PA4：软件片选
```

## 8. 模块接口

### 电机

```c
bsp_err_t mod_motor_init(void);
void mod_motor_enable(uint8_t enable);
bsp_err_t mod_motor_set_duty(mod_motor_id_t motor, int16_t duty);
bsp_err_t mod_motor_stop(mod_motor_id_t motor);
```

### 编码器

```c
bsp_err_t mod_encoder_init(void);
void mod_encoder_update(void);
int16_t mod_encoder_get_count(void);
int32_t mod_encoder_get_speed_cps(void);
void mod_encoder_reset(void);
```

### OLED

```c
bsp_err_t mod_oled_init(void);
bsp_err_t mod_oled_write_command(uint8_t command);
bsp_err_t mod_oled_write_data(const uint8_t *data, uint16_t len);
bsp_err_t mod_oled_clear(void);
bsp_err_t mod_oled_flush(void);
bsp_err_t mod_oled_show_char(uint8_t page, uint8_t column, char ch);
bsp_err_t mod_oled_show_string(uint8_t page, uint8_t column,
                               const char *text);
```

### 灰度

```c
bsp_err_t mod_gray_init(void);
bsp_err_t mod_gray_process(void);
bsp_err_t mod_gray_get(uint16_t raw[MOD_GRAY_CHANNELS]);
bsp_err_t mod_gray_get_position(int32_t *position);
void mod_gray_set_invert(uint8_t enable);
void mod_gray_invalidate(void);
```

灰度协议：

```text
$A,x1:0,x2:1,...,x8:7#
```

错误：

```text
BSP_ERR_EMPTY：暂无新帧
BSP_ERR_DATA：格式错误
BSP_ERR_TIMEOUT：200ms 内没有新帧
```

## 9. 应用层接口

```c
bsp_err_t app_init(void);
void app_loop(void);
bsp_err_t app_control_10ms(void);
bsp_err_t app_comm_100ms(void);
bsp_err_t app_health_100ms(void);
bsp_err_t app_display_200ms(void);
```

应用状态：

```text
IDLE
RUN
FAULT
```

初始化失败时：

```text
app_init 返回错误
main 记录日志
进入 APP_STATE_FAULT
```

## 10. CRC 接口

```c
uint16_t bsp_check_crc16(const uint8_t *data, uint16_t len);
bsp_err_t bsp_check_crc16_verify(const uint8_t *data,
                                 uint16_t len,
                                 uint16_t expected);
```

算法：

```text
CRC-16/CCITT-FALSE
poly = 0x1021
init = 0xFFFF
```

当前使用：

```text
CAN 0x100 状态帧
CAN 0x101 CRC 帧
```

## 11. 方式与适用场景总结

| 外设 | 阻塞 | 中断 | DMA | 已实现 |
|---|---|---|---|---|
| UART | 是 | F1 USART2 | 否 | 阻塞 + 中断 |
| CAN | 是 | 是 | 不支持 | 阻塞 + 中断 |
| I2C | 是 | 是 | 否 | 阻塞 + 中断 |
| SPI | F1 SPI1 | 否 | 是 | 阻塞 + DMA |

每个外设至少满足两种方式。

更详细的外设场景说明另见：

```text
docs/阻塞中断DMA说明.docx
```
