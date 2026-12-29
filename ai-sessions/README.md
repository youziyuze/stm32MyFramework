# AI 使用过程概述

本目录记录在 STM32F103 / STM32F407 框架开发过程中，AI 参与解决的问题、产出的代码和验证结果。

原则：

```text
AI 负责辅助设计、代码整理、错误排查和文档生成
所有代码以 Keil 编译和 host 测试为准
硬件验证以实际开发板观察为准
```

## 阶段记录

| 文档 | 内容 |
|---|---|
| [01-framework-error-log.md](01-framework-error-log.md) | 分层框架、统一错误码、日志、返回值改造 |
| [02-f4-port.md](02-f4-port.md) | 参考仓库对比、F4 最小移植、Keil F4 DFP |
| [03-tests-crc-driver-dirs.md](03-tests-crc-driver-dirs.md) | F1/F4 驱动分目录、host 测试、CRC-16 |

## 当前验证状态

```text
F1 构建：0 Error / 0 Warning
F4 构建：0 Error / 0 Warning
host 测试：checks=30 failures=0
F4 实体板：暂缓（当前无 C 板，未上电验证）
```

## 说明

AI 建议不能替代实际硬件确认。F4 的 USART6/TIM6 代码和编译已经完成，但仍需在 C 板上确认：

```text
[BOOT] boot f407
[TICK] tick
```
