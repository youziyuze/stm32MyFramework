# 阶段 02：参考仓库对比与 F4 最小移植

## 参考仓库

```text
https://github.com/Noble3339/new-electrical-exam
```

对照内容：

```text
六层结构
BSP Interface 与 Driver 分离
逻辑端口映射
C8T6 最小移植
C 板完整 F4 工程
host 测试
CRC
文档和 ai-sessions
```

## 发现的主要差距

1. 对方 F1/F4 驱动分目录，接口与驱动职责更清楚；
2. 对方有完整 F4 工程，我们当时只有 F1；
3. 对方有 host 测试；
4. 对方有 CRC-16 和协议校验；
5. 对方有完整文档和 Git 记录；
6. 对方 F4 使用 STM32F407IGH6 C 板。

## AI 参与的内容

1. 比较两个仓库的分层和外设实现；
2. 根据 C 板配置生成 F4 最小 CubeMX 工程；
3. 编写 F4 的 `bsp_uart_f4.c` 和 `bsp_tick_f4.c`；
4. 把 `bsp_err.c`、`bsp_log.c` 接入 F4 工程；
5. 增加 F4 的 BOOT/TICK 日志测试逻辑；
6. 发现 F4 Keil 缺少 STM32F4xx DFP；
7. 下载并安装 `Keil.STM32F4xx_DFP 2.17.1`；
8. 在 F4 工程中写入 PackID；
9. 用 Keil AC6 验证 F4 构建。

## F4 目标配置

```text
STM32F407IGH6
HSE 12MHz
SYSCLK 168MHz
USART6 PG14/PG9
TIM6 1ms
```

## 产出

```text
examples/f407_cboard_min/
bsp/port/stm32f4xx/bsp_uart_f4.c
bsp/port/stm32f4xx/bsp_tick_f4.c
```

F4 日志：

```text
[BOOT] boot f407
[TICK] tick
```

## 验证

```text
F4 Keil 构建：0 Error / 0 Warning
F4 工程 PackID：Keil.STM32F4xx_DFP.2.17.1
F4 实体板：暂缓（当前无 C 板，未上电验证）
```

## 遇到的问题

### 构建提示缺少编译器

最初 CubeMX 工程使用旧 ARM Compiler 5 配置。后来把目标改为：

```text
ARM Compiler 6.22
```

### Keil 没有 F4 器件包

本机只安装了 F1 DFP，执行 Build 可以，但下载/调试可能缺少器件和 Flash 算法。

处理：

```text
安装 Keil.STM32F4xx_DFP 2.17.1
```

### F4 识别的是哪个 UART

C 板丝印 UART1 对应 MCU 的 USART6：

```text
PG14 TX
PG9 RX
```

不是 USART1。

## 学到的东西

```text
跨型号移植先改时钟、引脚和定时器
C 板丝印名和 MCU 外设名不一定相同
Keil 编译通过不等于能下载，DFP 是独立依赖
HSE 频率错误会导致串口不通
```
