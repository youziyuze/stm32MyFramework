# 文档索引

## 1. 文档列表

| 文档 | 内容 |
|---|---|
| [architecture.md](architecture.md) | 分层、启动、循环、错误、日志、中断和移植结构 |
| [interfaces.md](interfaces.md) | BSP、Module、Application 接口与工作方式适用场景 |
| [porting.md](porting.md) | F1/F4 移植步骤、时钟、引脚、Keil 依赖 |
| [testing.md](testing.md) | 构建、host 测试、F4 上板验证清单 |
| [hardware.md](hardware.md) | F1/C 板引脚、串口、供电和调试接线 |
| [decisions.md](decisions.md) | 架构和实现决策 |
| [code-review.md](code-review.md) | 代码自检 |
| [submission.md](submission.md) | 提交检查表和 Issue 草稿 |
| [阻塞中断DMA说明.docx](阻塞中断DMA说明.docx) | 外设阻塞/中断/DMA 方式说明 |

## 2. 考核要求对应

### 要求 1：C 语言、BSP / Module / Application、业务不直接调用 HAL

状态：已完成。

证据：

```text
application/、module/ 中没有 HAL_ / __HAL_ 调用
F1/F4 驱动位于 bsp/port/stm32f1xx、bsp/port/stm32f4xx
```

相关文档：

```text
architecture.md
code-review.md
```

### 要求 2：每个外设至少支持两种方式并说明场景

状态：已完成。

| 外设 | 方式 |
|---|---|
| UART | 阻塞 + 中断 |
| CAN | 阻塞 + 中断 |
| I2C | 阻塞 + 中断 |
| SPI | 阻塞 + DMA |

相关文档：

```text
interfaces.md
阻塞中断DMA说明.docx
```

### 要求 3：统一错误码、日志、失败明确返回

状态：已完成。

证据：

```text
bsp/common/inc/bsp_err.h
bsp/common/inc/bsp_log.h
bsp/common/inc/bsp_check.h
host 测试：checks=30 failures=0
```

相关文档：

```text
interfaces.md
testing.md
```

### 要求 4：另一块不同型号 STM32 的最小移植

状态：代码和编译完成；因当前没有 C 板，实体板上电验证暂缓。

```text
目标：STM32F407IGH6 C 板
USART6：PG14/PG9
TIM6：1ms
Keil 编译：0 Error / 0 Warning
```

相关文档：

```text
porting.md
testing.md
submission.md
```

## 3. 当前验证结果

```text
F1 编译：0 Error / 0 Warning
F4 编译：0 Error / 0 Warning
host 测试：30 项检查通过
F4 实体板验证：暂缓（当前无 C 板）
```

## 4. 当前暂缓项

```text
F4 实体 C 板串口输出验证
F4 实体 C 板 TIM6 1ms tick 验证
GitHub 远程仓库推送
```

本地文档、README 和 AI 使用记录已补充。
