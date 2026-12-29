# F407 C 板最小移植验证

本目录用于验证框架可以在另一块不同型号 STM32 上完成最小移植。

## 目标板

```text
RoboMaster 开发板 C 型
STM32F407IGH6
HSE 12 MHz
SYSCLK 168 MHz
```

## 最小功能

```text
USART6 日志输出
TIM6 1 ms tick
```

C 板丝印 UART1 对应 MCU 的 USART6：

```text
USART6_TX = PG14
USART6_RX = PG9
```

串口参数：

```text
115200
8N1
```

## F4 驱动

```text
..\..\..\bsp\port\stm32f4xx\bsp_uart_f4.c
..\..\..\bsp\port\stm32f4xx\bsp_tick_f4.c
```

公共错误码和日志：

```text
..\..\..\bsp\common\src\bsp_err.c
..\..\..\bsp\common\src\bsp_log.c
```

## 启动行为

启动后输出：

```text
[BOOT] boot f407
```

之后每秒：

```text
[TICK] tick
```

## 构建

```text
MDK-ARM\f407_cboard_min.uvprojx
```

使用 Keil Arm Compiler 6.22：

```text
0 Error(s)
0 Warning(s)
```

## 注意

本工程只实现最小移植：

```text
UART6 阻塞发送
TIM6 1ms 中断
```

CAN/I2C/SPI 尚未迁移到 F4；F4 的 UART2 中断/DMA 也尚未实现。
