# STM32F103 / STM32F407 分层嵌入式框架

这是一个使用 C 语言编写的 STM32 裸机分层框架，面向 RoboMaster 电控考核的任务 01 Frameworks。

工程包含两块目标板：

- **STM32F103C8T6（F1）**：完整的外设、模块和应用层。
- **STM32F407IGH6（大疆 C 板，F4）**：最小移植验证，跑通串口日志和 1ms 定时器。

## 当前状态

已经完成：

```text
Application / Module / BSP / Port 分层
Application 和 Module 不直接调用 HAL
UART / CAN / I2C / SPI 外设封装
每个外设至少两种工作方式
统一 BSP 错误码
统一日志接口
初始化失败、通信错误、数据校验失败返回值
F1 完整工程
F4 最小移植工程
F1/F4 驱动分目录
host 单元测试
CRC-16/CCITT-FALSE 数据校验
Keil STM32F4xx DFP 2.17.1 安装
```

目前暂缓：

```text
F4 实体 C 板上板验证——当前没有 C 板，暂不上板
GitHub 远程仓库推送——还没有配置远程地址
```

F4 目前只验证到：

```text
Keil 编译 0 Error / 0 Warning
```

还需要在 C 板上实际看到：

```text
[BOOT] boot f407
[TICK] tick
```

## 目标板参数

### F1：STM32F103C8T6

```text
SYSCLK: 72 MHz
USART1: PA9 / PA10，115200
USART2: 中断接收
TIM3: 1 ms tick
TIM2: 18 kHz PWM
TIM4: 编码器接口
I2C2: OLED
CAN1: 1 Mbps
SPI1: 4.5 MHz，PA4 软件片选
```

### F4：STM32F407IGH6 C 板

```text
HSE: 12 MHz
SYSCLK: 168 MHz
USART6: PG14 / PG9，115200，日志串口
TIM6: 1 ms tick
```

F4 工程目前只包含最小 BSP：

```text
bsp/port/stm32f4xx/bsp_uart_f4.c
bsp/port/stm32f4xx/bsp_tick_f4.c
```

## 目录结构

```text
application/            应用层：初始化、主循环、控制、通信、显示、健康检查
module/                 设备模块：电机、编码器、OLED、灰度
bsp/inc/                硬件无关的 BSP 接口声明
bsp/common/             错误码、日志、CRC 等公共代码
bsp/port/stm32f1xx/     F1 驱动实现
bsp/port/stm32f4xx/     F4 驱动实现
Core/                   F1 CubeMX 生成代码
Drivers/                F1 HAL/CMSIS
MDK-ARM/                F1 Keil 工程
examples/f407_cboard_min/ F4 最小移植工程
tests/host/             主机端单元测试
docs/                   开发文档
ai-sessions/            AI 使用过程概述
```

## 分层关系

```text
Application
    ↓
Module
    ↓
BSP Interface
    ↓
BSP Driver / Port
    ↓
HAL / CubeMX
```

当前满足：

```text
Application 和 Module 中不出现 HAL_ 或 __HAL_ 调用
硬件相关实现在 bsp/port/<mcu> 中
```

## 外设与工作方式

| 外设 | 方式 |
|---|---|
| USART1 | 阻塞发送 |
| USART2 | 中断接收环形缓冲 |
| CAN1 | 阻塞发送 + 中断接收队列 |
| I2C2 | 阻塞 + 中断 |
| SPI1 | 阻塞 + DMA |
| PWM | TIM2 |
| 编码器 | TIM4 |
| 定时器 | TIM3，F1 1ms |
| 定时器 | TIM6，F4 1ms |

更详细的适用场景见 [docs/interfaces.md](docs/interfaces.md)。

## 统一错误与日志

错误码在：

```text
bsp/common/inc/bsp_err.h
```

主要错误码：

```text
BSP_OK
BSP_ERR_PARAM
BSP_ERR_NOT_INIT
BSP_ERR_TIMEOUT
BSP_ERR_BUSY
BSP_ERR_IO
BSP_ERR_DATA
BSP_ERR_EMPTY
BSP_ERR_FULL
BSP_ERR_UNSUPPORTED
```

日志接口：

```text
bsp/common/inc/bsp_log.h
```

使用：

```c
BSP_LOG_ERROR("APP", err);
```

日志通过 USART1 / F4 USART6 输出。

## F1 构建

打开：

```text
MDK-ARM/stm32MyFramework.uvprojx
```

目标：

```text
stm32MyFramework
```

编译结果：

```text
0 Error(s)
0 Warning(s)
```

## F4 构建

打开：

```text
examples/f407_cboard_min/MDK-ARM/f407_cboard_min.uvprojx
```

目标：

```text
f407_cboard_min
```

编译结果：

```text
0 Error(s)
0 Warning(s)
```

构建前需要安装：

```text
ARM Compiler 6.22
STM32F4xx_DFP 2.17.1
```

## F4 上板验证

连接：

```text
C 板 UART1 TX = PG14 → USB-TTL RX
C 板 UART1 RX = PG9  → USB-TTL TX
GND 共地
```

串口设置：

```text
115200 8N1
```

预期输出：

```text
[BOOT] boot f407
[TICK] tick
[TICK] tick
```

F4 的 SWD 下载需要 ST-Link 或 DAPLink，C 板的 USB 口不是调试器。

## host 测试

运行：

```powershell
powershell -ExecutionPolicy Bypass -File D:\stm32MyFramework\tests\host\build.ps1
```

当前结果：

```text
checks=30 failures=0
```

测试覆盖：

```text
bsp_err
bsp_check CRC-16
bsp_log
mod_gray 帧解析
mod_gray 位置计算
mod_gray 超时
mod_gray 错误帧
```

## CRC-16

公共接口：

```c
uint16_t bsp_check_crc16(const uint8_t *data, uint16_t len);
bsp_err_t bsp_check_crc16_verify(const uint8_t *data,
                                 uint16_t len,
                                 uint16_t expected);
```

应用层 CAN 遥测现在分两帧：

```text
0x100：8 字节状态数据
0x101：0x100 数据的 CRC-16
```

## 文档

- [docs/README.md](docs/README.md)：文档索引与考核要求对照
- [docs/architecture.md](docs/architecture.md)：架构、启动、并发、错误模型
- [docs/interfaces.md](docs/interfaces.md)：接口与适用场景
- [docs/porting.md](docs/porting.md)：F1/F4 移植步骤
- [docs/testing.md](docs/testing.md)：构建、host 测试、F4 上板验证
- [docs/hardware.md](docs/hardware.md)：引脚和接线
- [docs/decisions.md](docs/decisions.md)：架构决策
- [docs/code-review.md](docs/code-review.md)：代码自检
- [docs/submission.md](docs/submission.md)：提交检查表

## AI 使用记录

见 [ai-sessions/README.md](ai-sessions/README.md)。

## 已知限制

```text
F4 因当前没有 C 板，实体上板验证暂缓；代码和编译已完成
F4 只实现 UART6 + TIM6 最小驱动
F4 没有实现 CAN/I2C/SPI/UART2
F1 USART1 当前以阻塞发送为主，USART2 为中断接收
F1 没有 UART DMA
F1 的 CRC 已用于 CAN 遥测，灰度协议本身不带 CRC
```

## 说明

项目不使用 FreeRTOS，当前为裸机时间片调度。
