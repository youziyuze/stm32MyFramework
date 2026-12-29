# 设计决策记录

## D-001：使用三层主体结构

采用：

```text
Application → Module → BSP → HAL
```

BSP 内部再分成：

```text
接口声明：bsp/inc
公共代码：bsp/common
MCU 驱动：bsp/port/<mcu>
```

原因：

- 满足 C 语言和 BSP/Module/Application 分层要求；
- 保持目录简单，适合当前阶段；
- 换 MCU 时只改 `bsp/port` 和工程配置。

## D-002：不使用 FreeRTOS

当前使用裸机时间片循环：

```text
10 ms：控制
100 ms：遥测
100 ms：健康检查
200 ms：OLED
```

原因：

- 当前考核不要求 FreeRTOS 架构；
- 裸机调度更容易理解和调试；
- 后续可以在 Application 外再接入 RTOS。

## D-003：统一错误码

所有可能失败的初始化、通信、数据接口使用：

```cpp
bsp_err_t
```

HAL 状态统一映射：

```text
HAL_OK      → BSP_OK
HAL_ERROR   → BSP_ERR_IO
HAL_BUSY    → BSP_ERR_BUSY
HAL_TIMEOUT → BSP_ERR_TIMEOUT
```

原因：

```text
调用方不直接依赖 HAL_StatusTypeDef
业务层可以统一记录日志和处理
```

## D-004：统一日志接口

日志只通过：

```c
bsp_log_info
bsp_log_error
BSP_LOG_ERROR
```

输出。

F1 走 USART1，F4 走 USART6。

原因：

```text
业务层不直接调用 HAL_UART
错误日志自动带错误码和源文件行号
```

## D-005：外设方式

选择：

| 外设 | 已实现方式 |
|---|---|
| USART | 阻塞 + 中断 |
| CAN | 阻塞 + 中断 |
| I2C | 阻塞 + 中断 |
| SPI | 阻塞 + DMA |

原因：

- 满足每个外设至少两种方式；
- USART 日志用阻塞，灰度用中断；
- CAN 使用硬件 RX 中断队列；
- SPI 长数据用 DMA。

没有实现 CAN DMA，因为 F103 bxCAN 不支持标准 CAN DMA 请求。

## D-006：灰度数据校验

灰度模块使用：

```text
帧头 $A
8 个通道字段
帧尾 #
200ms 无新帧超时
```

错误区分：

```text
BSP_ERR_EMPTY
BSP_ERR_DATA
BSP_ERR_TIMEOUT
```

灰度传感器协议本身没有 CRC，因此目前做的是帧格式和超时校验。

## D-007：增加 CRC-16

新增：

```text
bsp/common/inc/bsp_check.h
bsp/common/src/bsp_check.c
```

算法：

```text
CRC-16/CCITT-FALSE
多项式 0x1021
初值 0xFFFF
```

当前应用：

```text
CAN 0x100 状态帧
CAN 0x101 CRC 帧
```

原因：

- 满足数据校验要求；
- 给后续 SPI/CAN 协议提供通用校验工具。

## D-008：F4 最小移植

F4 采用 C 板：

```text
STM32F407IGH6
HSE 12MHz
USART6 PG14/PG9
TIM6 1ms
```

只实现：

```text
UART6 阻塞日志
TIM6 1ms tick
```

原因：

- 考核只要求换型号后至少跑通串口和一个定时器；
- 先把跨型号最小链路跑通，再补完整外设。

## D-009：F1/F4 驱动分目录

F1：

```text
bsp/port/stm32f1xx/
```

F4：

```text
bsp/port/stm32f4xx/
```

公共接口和公共代码不放进 MCU 目录。

## D-010：host 测试

增加：

```text
tests/host/
```

用 gcc 在 PC 端测试纯逻辑：

```text
bsp_err
bsp_check
bsp_log
mod_gray
```

原因：

- 不依赖 STM32 硬件；
- 每次修改公共逻辑都可以快速回归；
- 当前 30 项检查通过。

## D-011：F4 Keil 依赖

F4 工程需要安装：

```text
STM32F4xx_DFP 2.17.1
ARM Compiler 6.22
```

缺少 DFP 时可能出现：

```text
器件不可用
下载失败
无法加载 Flash 算法
```

本机已经补装 F4 DFP，并在工程中写入 PackID。

## D-012：当前已知限制

```text
F4 还没有实体板上电验证
F4 只做最小 UART + TIM6
F4 没有 CAN/I2C/SPI/UART2 BSP
F1 USART 没有 DMA
灰度协议没有 CRC 字段
```
