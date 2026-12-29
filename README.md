# RM 2027 电控考核 · 任务 01 Frameworks

> 更新：2026-12-29 ｜ 状态：任务 01 框架主体完成；F1 完整，F4 最小移植代码和编译完成，实体 C 板上板验证因当前没有 C 板暂缓；文档、host 测试、CRC 和 Git 记录已完成；GitHub 公开仓库：https://github.com/youziyuze/stm32MyFramework。

目标：只做任务 01（Frameworks），任务 02 暂不启动。

## 目标板

- **STM32F103C8T6（F1）**：完整外设、模块和应用层。
- **RoboMaster 开发板 C 型（STM32F407IGH6，F4）**：最小移植验证，USART6 日志 + TIM6 1ms。

两块板是 F1 → F4 跨系列移植，不是同系列换型号。

## 推进顺序

1. F1：时钟 → 1ms tick → UART 日志 → 统一错误码和日志；
2. F1：补齐 CAN、I2C、SPI、模块和应用层；
3. F4：UART + 一个定时器最小移植；
4. host 测试、CRC-16、驱动分目录、文档和 Git 记录；
5. F4 实体 C 板上板验证——当前没有 C 板，暂缓。

## 起点进度（2026-12-28，开始整理这个框架时）

起点是自己前期的 STM32F103C8T6 灰度车工程：

```text
已有：
F1 CubeMX 工程
电机 / 编码器 / OLED / 灰度模块
UART / CAN / I2C / SPI / PWM / 编码器 / GPIO / tick 的 F1 基础 BSP
基础 Application 调度和控制

当时还没有：
统一 bsp_err_t 错误码
统一 bsp_log 日志
F4 最小移植工程
host 单元测试
CRC-16 通用校验
完整的架构 / 移植 / 测试文档
Git 提交记录
```

## 当前进度（更新至 2026-12-29）

本次从起点开始，已经完成代码重构、错误处理、host 测试、CRC、F4 最小移植、文档和本地 Git 记录。

- **F1 CubeMX 工程**：`MDK-ARM/stm32MyFramework.uvprojx`
  - HSE 8MHz → SYSCLK 72MHz；
  - USART1 PA9/PA10 115200，用于日志；
  - USART2 PA2/PA3 中断接收，用于灰度；
  - TIM3 1ms；
  - TIM2 18kHz PWM，TIM4 编码器；
  - I2C2 OLED；
  - CAN1 1Mbps；
  - SPI1 4.5MHz，PA4 软件片选。
- **F1 BSP**：UART、CAN、I2C、SPI、PWM、编码器、GPIO、tick 已完成。
  - UART：阻塞 + 中断；
  - CAN：阻塞 + 中断；
  - I2C：阻塞 + 中断；
  - SPI：阻塞 + DMA。
- **F1 模块**：`mod_motor`、`mod_encoder`、`mod_oled`、`mod_gray`。
- **F1 应用**：`app_init`、`app_loop`、控制、通信、显示、健康检查；有 IDLE/RUN/FAULT 状态。
- **统一错误码和日志**：`bsp_err`、`bsp_log`，初始化失败、通信错误、灰度格式错误和 200ms 超时都有返回值。
- **CRC-16**：`bsp_check`，CRC-16/CCITT-FALSE；CAN 遥测分 0x100 状态帧和 0x101 CRC 帧。
- **host 测试**：`tests/host`，30 项检查通过。
- **F4 工程**：`examples/f407_cboard_min`
  - C 板 HSE 12MHz → SYSCLK 168MHz；
  - USART6 PG14/PG9，115200；
  - TIM6 1ms；
  - 已实现 `bsp_uart_f4.c`、`bsp_tick_f4.c`；
  - Keil 编译 0 Error / 0 Warning。
- **F4 Keil 依赖**：已安装 `STM32F4xx_DFP 2.17.1`。
- **F4 上板**：当前没有 C 板，暂不上电验证；不能标记为“实际跑通”。
- **文档**：`docs/` 已补齐架构、接口、移植、测试、硬件、决策、自检、提交检查。
- **AI 使用记录**：`ai-sessions/` 按阶段记录。
- **Git**：公开仓库已建立并推送：<https://github.com/youziyuze/stm32MyFramework>

## 架构

```text
Application
    ↓
Module
    ↓
BSP Interface / Common
    ↓
BSP Port: stm32f1xx / stm32f4xx
    ↓
HAL / CubeMX
```

当前检查：

```text
Application 和 Module 中没有 HAL_ / __HAL_ 调用
F1/F4 驱动分别位于 bsp/port/stm32f1xx 和 bsp/port/stm32f4xx
```

架构图见 [docs/architecture.svg](docs/architecture.svg)。

## 目录结构

```text
application/             应用层
module/                  设备模块
bsp/inc/                 BSP 接口声明
bsp/common/              错误码、日志、CRC
bsp/port/stm32f1xx/      F1 驱动
bsp/port/stm32f4xx/      F4 驱动
Core/Drivers/MDK-ARM/    F1 CubeMX 和 Keil 工程
examples/f407_cboard_min/ F4 最小移植工程
tests/host/              PC 端 host 测试
docs/                    开发文档
ai-sessions/             AI 使用过程记录
```

## 文档

- [docs/README.md](docs/README.md)：文档索引和考核要求对照
- [docs/architecture.md](docs/architecture.md)：架构、启动、并发、错误模型
- [docs/interfaces.md](docs/interfaces.md)：接口与适用场景
- [docs/porting.md](docs/porting.md)：F1/F4 移植步骤
- [docs/testing.md](docs/testing.md)：构建、host 测试、F4 验证清单
- [docs/hardware.md](docs/hardware.md)：引脚和接线
- [docs/decisions.md](docs/decisions.md)：架构决策
- [docs/code-review.md](docs/code-review.md)：代码自检
- [docs/submission.md](docs/submission.md)：提交检查表
- [ai-sessions/README.md](ai-sessions/README.md)：AI 使用过程概述

## 验证

### host 测试

```powershell
powershell -ExecutionPolicy Bypass -File D:\stm32MyFramework\tests\host\build.ps1
```

结果：

```text
checks=30 failures=0
```

### 构建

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

## 已知限制

- **F4 实体 C 板没有上电验证**：代码和编译完成，但当前不能写成“串口和 TIM6 已跑通”；
- F4 只实现 USART6 + TIM6，没有实现 F4 CAN/I2C/SPI/UART2；
- F1 的 UART 没有 DMA；
- 灰度传感器协议本身没有 CRC 字节；
- 任务 02 没有启动。

## 代码基础说明

当前设备模块和基础车控参考了自己前期的 E2025 灰度车代码，并重新整理为 BSP/Module/Application 分层；CAN/I2C/SPI BSP、统一错误码、日志、CRC、host 测试和 F4 最小移植是本次框架阶段新增或重构的内容。

## 参考

- 自己前期 E2025 灰度车工程：`D:\deepseek-harness\default-workspace\e2025_gray_car`
