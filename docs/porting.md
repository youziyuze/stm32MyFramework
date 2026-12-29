# 移植说明

## 1. 目标

验证同一套接口和公共代码可以在两块不同型号的 STM32 上使用：

```text
STM32F103C8T6（F1）     完整工程
STM32F407IGH6 C 板（F4） 最小移植：UART + TIM6
```

## 2. 已经统一的目录

```text
bsp/inc/                 两种 MCU 共用接口声明
bsp/common/              错误码、日志、CRC 公共代码
bsp/port/stm32f1xx/      F1 驱动
bsp/port/stm32f4xx/      F4 驱动
```

F1 驱动：

```text
bsp/port/stm32f1xx/bsp_uart_f1.c
bsp/port/stm32f1xx/bsp_tick_f1.c
bsp/port/stm32f1xx/bsp_pwm_f1.c
bsp/port/stm32f1xx/bsp_encoder_f1.c
bsp/port/stm32f1xx/bsp_gpio_f1.c
bsp/port/stm32f1xx/bsp_can_f1.c
bsp/port/stm32f1xx/bsp_i2c_f1.c
bsp/port/stm32f1xx/bsp_spi_f1.c
```

F4 驱动：

```text
bsp/port/stm32f4xx/bsp_uart_f4.c
bsp/port/stm32f4xx/bsp_tick_f4.c
```

F4 最小工程只编译：

```text
bsp/common/src/bsp_err.c
bsp/common/src/bsp_log.c
bsp/common/src/bsp_check.c
bsp/port/stm32f4xx/bsp_uart_f4.c
bsp/port/stm32f4xx/bsp_tick_f4.c
```

不编译 F1 驱动。

## 3. F4 目标板

```text
RoboMaster 开发板 C 型
MCU：STM32F407IGH6
HSE：12 MHz
SYSCLK：168 MHz
APB1：42 MHz
APB2：84 MHz
```

串口日志：

```text
C 板丝印 UART1 = MCU USART6
USART6_TX = PG14
USART6_RX = PG9
115200 8N1
```

定时器：

```text
TIM6
Prescaler = 83
Period = 999
84 MHz / (83 + 1) / (999 + 1) = 1 kHz
```

## 4. Keil 软件依赖

F4 工程需要：

```text
ARM Compiler 6.22
STM32F4xx_DFP 2.17.1
```

本机安装位置：

```text
E:\keil\ARM\ARMCLANG\Bin
E:\keil\Keil\STM32F4xx_DFP\2.17.1
```

F4 工程中已经写入：

```xml
<PackID>Keil.STM32F4xx_DFP.2.17.1</PackID>
```

如果 Keil 仍提示找不到 F4 器件：

1. 关闭 Keil；
2. 关闭 Pack Installer；
3. 重新打开 Keil；
4. 在 Pack Installer 中确认 `STM32F4xx_DFP 2.17.1` 已安装。

## 5. F4 最小工程

工程：

```text
examples/f407_cboard_min/MDK-ARM/f407_cboard_min.uvprojx
```

配置来自参考仓库的 C 板 CubeMX 配置：

```text
example/f407_cboard_min/f407_cboard_min.ioc
```

目前 F4 代码只使用：

```text
USART6
TIM6
```

C 板 `.ioc` 里还有 CAN/I2C/SPI 等 CubeMX 外设初始化，但 F4 还没有为它们提供 BSP 实现。

## 6. F4 应用启动代码

`main.c` 中：

```c
if (bsp_tick_init() != BSP_OK)
{
    Error_Handler();
}

bsp_log_info("BOOT", "boot f407");

while (1)
{
    uint32_t now = bsp_tick_get();

    if ((uint32_t)(now - last_tick) >= 1000u)
    {
        last_tick = now;
        bsp_log_info("TICK", "tick");
    }
}
```

## 7. F4 上板验证步骤

### 7.1 连接调试器

C 板使用 SWD 下载，需要：

```text
ST-Link 或 DAPLink
SWDIO
SWCLK
GND
3.3V
```

C 板的 USB 口不是调试器。

### 7.2 连接串口

```text
C 板 UART1 TX = PG14 → USB-TTL RX
C 板 UART1 RX = PG9  → USB-TTL TX
GND 共地
```

串口助手：

```text
115200 8N1
```

### 7.3 预期结果

```text
[BOOT] boot f407
[TICK] tick
[TICK] tick
```

### 7.4 当前状态

```text
F4 工程编译：已通过，0 Error / 0 Warning
F4 实体板上电验证：暂缓（当前没有 C 板）
```

需要在实体 C 板上确认串口输出和 1 秒 tick 后才能标记该项完成；当前不能算硬件跑通。

## 8. 换其他 F4 板时要改什么

只需要改板级和驱动：

```text
HSE 频率
SYSCLK 时钟树
USART 引脚和实例
TIMx 定时器
CubeMX 工程
```

接口和公共代码保持不变：

```text
bsp_err.h
bsp_log.h
bsp_check.h
bsp_tick.h
bsp_uart.h
```

如果目标不是 STM32F407IGH6 C 板，需要重新确认：

```text
HSE 是 8 MHz 还是 12 MHz
USART6 还是 USART1
PA9/PA10 还是 PG14/PG9
TIM6 还是其他定时器
```

## 9. 常见问题

### 9.1 Keil 找不到 F4 器件

原因：缺少 STM32F4xx DFP。

处理：

```text
安装 Keil.STM32F4xx_DFP 2.17.1
关闭并重启 Keil
```

### 9.2 下载失败

检查：

```text
ST-Link 或 DAPLink 是否连接
SWD 引脚是否接对
C 板供电是否正常
BOOT0 是否为低
Keil 的 Debug 是否选择正确调试器
```

### 9.3 串口无输出

检查：

```text
是否接 C 板 UART1
是否是 PG14/PG9
是否 115200 8N1
GND 是否共地
是否 BOOT0 被拉高
```

### 9.4 串口乱码

检查：

```text
C 板 HSE 是否为 12 MHz
SystemClock_Config 是否配置到 168 MHz
USART6 是否启用
实际接线是否接到了其他 UART
```
