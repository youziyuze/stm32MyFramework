# 硬件与引脚

## 1. F1：STM32F103C8T6

### 1.1 时钟与调试

```text
HSE：8 MHz
SYSCLK：72 MHz
SWDIO：PA13
SWCLK：PA14
```

### 1.2 外设引脚

| 功能 | 外设 | 引脚 |
|---|---|---|
| 日志串口 | USART1 | PA9 TX / PA10 RX |
| 灰度串口 | USART2 | PA2 TX / PA3 RX |
| 电机 PWM A | TIM2_CH1 | PA0 |
| 电机 PWM B | TIM2_CH2 | PA1 |
| 电机 STBY | GPIO | PB0 |
| 电机 AIN1 | GPIO | PB12 |
| 电机 AIN2 | GPIO | PB13 |
| 电机 BIN1 | GPIO | PB14 |
| 电机 BIN2 | GPIO | PB15 |
| 编码器 | TIM4_CH1/2 | PB6 / PB7 |
| OLED | I2C2 | PB10 SCL / PB11 SDA |
| CAN | CAN1 | PA11 RX / PA12 TX |
| SPI | SPI1 | PA5 SCK / PA6 MISO / PA7 MOSI |
| SPI 片选 | 软件 GPIO | PA4 |

### 1.3 串口接线

日志：

```text
PA9  TX → USB-TTL RX
PA10 RX → USB-TTL TX
GND 共地
```

固定参数：

```text
115200 8N1
```

灰度：

```text
PA2 TX → 灰度模块 RX
PA3 RX → 灰度模块 TX
GND 共地
```

### 1.4 安全说明

```text
上电前确认电机驱动供电和逻辑供电共地
调试阶段先不要接电机
电机 STBY 初始为低
```

## 2. F4：STM32F407IGH6 C 板

### 2.1 时钟与调试

```text
HSE：12 MHz
SYSCLK：168 MHz
SWD：C 板 SWD 下载口
```

C 板 USB 口不是调试器，下载需要：

```text
ST-Link 或 DAPLink
SWDIO / SWCLK / GND / 3.3V
```

### 2.2 最小移植使用的外设

| 功能 | 外设 | 引脚 |
|---|---|---|
| 日志串口 | USART6 | PG14 TX / PG9 RX |
| 定时器 | TIM6 | 内部 |

串口接线：

```text
C 板 UART1 TX = PG14 → USB-TTL RX
C 板 UART1 RX = PG9  → USB-TTL TX
GND 共地
```

串口参数：

```text
115200 8N1
```

### 2.3 C 板其他配置

当前 F4 工程的 CubeMX 配置来自 C 板，包含以下外设，但 F4 BSP 还没有实现它们：

```text
CAN1：PD0 / PD1
CAN2：PB5 / PB6
I2C2：PF0 SDA / PF1 SCL
SPI2：PB12 CS / PB13 SCK / PB14 MISO / PB15 MOSI
USART1：PA9 TX / PB7 RX
```

这些外设在 F1 工程中仍可继续使用。

### 2.4 C 板供电

```text
USB 或 24V 输入（8-28V）
```

注意：

```text
如果只做 UART + TIM6 最小验证，使用可靠供电即可
CAN 收发器需要 5V 轨，做 CAN 测试前要确认 5V 供电
调试时避免电机意外动作
```

## 3. STM32F407 Keil 依赖

F4 工程需要安装：

```text
ARM Compiler 6.22
STM32F4xx_DFP 2.17.1
```

安装位置：

```text
E:\keil\ARM\ARMCLANG\Bin
E:\keil\Keil\STM32F4xx_DFP\2.17.1
```

## 4. 接线检查顺序

下载前：

```text
1. 调试器 SWD 接线
2. 板子供电
3. BOOT0 电平
4. GND 共地
5. 串口 TX/RX 交叉
```

串口无输出时按这个顺序排查，不要先改代码。
