# 代码自检

## 1. 分层检查

检查 Application 和 Module 是否直接调用 HAL：

```powershell
Get-ChildItem D:\stm32MyFramework\application,
              D:\stm32MyFramework\module -Recurse -File -Include *.c,*.h |
  Select-String -Pattern 'HAL_|__HAL_'
```

结果：

```text
无输出
```

结论：

```text
Application 和 Module 没有直接调用 HAL
```

## 2. 接口检查

公共接口：

```text
bsp/inc/bsp_uart.h
bsp/inc/bsp_tick.h
bsp/inc/bsp_can.h
bsp/inc/bsp_i2c.h
bsp/inc/bsp_spi.h
bsp/common/inc/bsp_err.h
bsp/common/inc/bsp_log.h
bsp/common/inc/bsp_check.h
```

F1/F4 驱动实现分别位于：

```text
bsp/port/stm32f1xx/
bsp/port/stm32f4xx/
```

F4 最小工程没有编译 F1 驱动。

## 3. 初始化错误检查

初始化接口返回 `bsp_err_t`：

```text
bsp_tick_init
bsp_pwm_init
bsp_encoder_init
bsp_spi_init
bsp_can_init
bsp_uart2_start_receive

mod_motor_init
mod_encoder_init
mod_gray_init
mod_oled_init
```

`app_init()` 对每一步检查返回值，失败后：

```text
BSP_LOG_ERROR
返回错误码
main 进入 APP_STATE_FAULT
```

## 4. 通信错误检查

已检查：

```text
bsp_uart_write
bsp_can_send
bsp_can_send_blocking
bsp_can_receive
bsp_can_read_received
bsp_i2c_write/read/it
bsp_spi_transmit/receive/dma
mod_oled 操作
mod_gray 读取
app_comm
app_display
app_health
app_control
```

错误码包括：

```text
PARAM / NOT_INIT / TIMEOUT / BUSY / IO / DATA / EMPTY / FULL / UNSUPPORTED
```

## 5. 数据校验检查

灰度：

```text
帧头
8 通道
帧尾
200ms 超时
```

CRC：

```text
CRC-16/CCITT-FALSE
标准测试向量 0x29B1
```

CAN 遥测：

```text
0x100 状态帧
0x101 CRC 帧
```

## 6. 方式数量检查

| 外设 | 实现方式 | 是否满足 |
|---|---|---|
| UART | 阻塞 + 中断 | 是 |
| CAN | 阻塞 + 中断 | 是 |
| I2C | 阻塞 + 中断 | 是 |
| SPI | 阻塞 + DMA | 是 |

## 7. 构建检查

F1：

```text
0 Error(s)
0 Warning(s)
```

F4：

```text
0 Error(s)
0 Warning(s)
```

## 8. host 测试检查

```text
checks=30 failures=0
```

## 9. 剩余风险

```text
F4 还没有实体板上电验证
F4 的 UART2 目前是接口桩
F4 的 CAN/I2C/SPI 尚未实现
F1 的 USART 没有 DMA
F4 工程包含 C 板的完整 CubeMX 配置，但只使用 UART6/TIM6
```

## 10. 结论

代码层面：

```text
分层、错误码、日志、两种工作方式、CRC、host 测试、跨型号目录分离
```

已经完成。

还需要：

```text
F4 实体板串口 + TIM6 验证
```
