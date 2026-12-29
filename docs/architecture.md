# 架构说明

![分层架构](architecture.svg)

## 1. 分层结构

当前工程采用 C 语言，分为：

```text
Application
    ↓
Module
    ↓
BSP Interface / Common
    ↓
BSP Port / Driver
    ↓
HAL / CubeMX
```

各层职责：

| 层 | 负责内容 |
|---|---|
| Application | 初始化顺序、主循环调度、控制、通信、显示、健康检查 |
| Module | 电机、编码器、OLED、灰度等设备逻辑 |
| BSP Interface / Common | 错误码、日志、CRC、对外接口声明 |
| BSP Port / Driver | F1/F4 的 HAL 适配和外设实现 |
| HAL / CubeMX | 芯片启动、时钟、GPIO、外设与中断入口 |

依赖只允许向下调用。

检查结果：

```text
application 和 module 中没有 HAL_ / __HAL_ 调用
```

## 2. 目录说明

```text
application/inc/                  应用层头文件
application/src/                  应用层源文件
module/inc/                       设备模块头文件
module/src/                       设备模块源文件
bsp/inc/                          BSP 接口声明
bsp/common/inc/                   bsp_err / bsp_log / bsp_check
bsp/common/src/                   公共实现
bsp/port/stm32f1xx/               STM32F103 驱动
bsp/port/stm32f4xx/               STM32F407 驱动
Core/                             F1 CubeMX 生成代码
Drivers/                          F1 HAL / CMSIS
MDK-ARM/                          F1 Keil 工程
examples/f407_cboard_min/         F4 最小移植工程
tests/host/                       PC 端 host 测试
docs/                             开发文档
ai-sessions/                      AI 使用过程概述
```

## 3. 目标板

### 3.1 F1：STM32F103C8T6

```text
SYSCLK: 72 MHz
USART1: PA9 TX / PA10 RX，115200
USART2: 中断接收
TIM3: 1 ms tick
TIM2: 18 kHz PWM
TIM4: 编码器接口
I2C2: OLED
CAN1: 1 Mbps
SPI1: 4.5 MHz，PA4 软件片选
```

### 3.2 F4：STM32F407IGH6 C 板

```text
HSE: 12 MHz
SYSCLK: 168 MHz
APB1: 42 MHz
APB2: 84 MHz
USART6: PG14 TX / PG9 RX，115200
TIM6: 1 ms tick
```

F4 目前只实现最小移植：

```text
UART6 阻塞日志
TIM6 1ms tick
```

F4 的 CAN/I2C/SPI/UART2 尚未移植。

## 4. 启动流程

F1 启动：

```text
Reset
  → HAL_Init
  → SystemClock_Config
  → MX_GPIO_Init
  → MX_USART1 / MX_USART2 / MX_I2C2 / MX_CAN1 / MX_SPI1 / MX_TIM2 / MX_TIM3 / MX_TIM4
  → app_init()
       → bsp_tick_init
       → mod_motor_init
       → mod_encoder_init
       → mod_gray_init
       → bsp_can_init
       → mod_oled_init
  → app_loop()
```

F4 启动：

```text
Reset
  → HAL_Init
  → SystemClock_Config
  → MX_GPIO_Init
  → MX_USART6_UART_Init
  → MX_TIM6_Init
  → 其他 C 板生成外设初始化
  → bsp_tick_init()
  → bsp_log_info("BOOT", "boot f407")
  → while (1) 每秒打印 TICK
```

## 5. 应用循环

F1 的 `app_loop()` 是裸机时间片循环：

```text
10 ms：控制任务
100 ms：CAN 遥测
100 ms：健康检查
200 ms：OLED 显示
```

时间比较使用无符号回绕写法：

```c
if ((uint32_t)(now - last) >= period)
```

## 6. 错误模型

统一错误码：

```c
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

错误处理原则：

1. 初始化失败返回 `bsp_err_t`；
2. HAL 返回值统一映射为 BSP 错误码；
3. 通信超时返回 `BSP_ERR_TIMEOUT`；
4. 忙状态返回 `BSP_ERR_BUSY`；
5. 数据格式或 CRC 校验失败返回 `BSP_ERR_DATA`；
6. 应用层检查返回值并记录日志；
7. `app_init()` 失败后由 main 进入 FAULT 状态。

## 7. 日志模型

```c
bsp_log_info("TAG", "message");
bsp_log_error("TAG", err, __FILE__, __LINE__);
BSP_LOG_ERROR("APP", err);
```

日志输出：

```text
[TAG] message
[TAG] BSP_ERR_TIMEOUT file.c:42
```

F1 日志走 USART1，F4 日志走 USART6。

## 8. 中断与缓冲

| 路径 | 实现 |
|---|---|
| USART2 接收 | 中断接收环形缓冲区 |
| CAN 接收 | RX FIFO0 中断队列，16 帧 |
| 灰度接收 | USART2 中断 + 行协议解析 |
| SPI DMA | 发送/接收完成回调 |
| I2C 中断 | EV/ER 回调更新传输状态 |
| F1 tick | TIM3 更新中断 |
| F4 tick | TIM6 更新中断 |

约定：

```text
中断中不调用阻塞日志
中断中不做动态内存分配
ISR 只做短处理，主循环做协议和业务
```

## 9. 跨型号移植结构

```text
bsp/inc/                 两种 MCU 共用接口
bsp/common/              两种 MCU 共用公共代码
bsp/port/stm32f1xx/      F1 具体实现
bsp/port/stm32f4xx/      F4 具体实现
```

F1 和 F4 使用同一套：

```c
bsp_tick.h
bsp_uart.h
bsp_err.h
bsp_log.h
```

F4 最小工程只编译公共代码和 F4 驱动，不编译 F1 驱动。

## 10. 设计取舍

- 不使用 FreeRTOS，按用户要求先做裸机框架；
- 接口保持简单，没有引入完整六层 Port 目录；
- F1 保留完整设备与模块，F4 先完成最小移植；
- F4 目标按参考仓库的 C 板配置；
- 通用 CRC 通过 `bsp_check` 提供，当前用于 CAN 遥测 CRC 帧。
