# 测试与验证记录

## 1. 当前结论

```text
F1 编译：0 Error / 0 Warning
F4 编译：0 Error / 0 Warning
host 测试：30 项检查全部通过
F4 实体板上电验证：暂缓（当前没有 C 板）
```

## 2. F1 构建

工程：

```text
MDK-ARM/stm32MyFramework.uvprojx
```

工具链：

```text
Arm Compiler 6.22
```

最近一次构建结果：

```text
0 Error(s)
0 Warning(s)
Program Size: Code=27350 RO-data=742 RW-data=12 ZI-data=4060
```

## 3. F4 构建

工程：

```text
examples/f407_cboard_min/MDK-ARM/f407_cboard_min.uvprojx
```

工具链：

```text
Arm Compiler 6.22
```

最近一次构建结果：

```text
0 Error(s)
0 Warning(s)
Program Size: Code=15302 RO-data=450 RW-data=12 ZI-data=2124
```

F4 工程使用：

```text
STM32F407IGH6
STM32F4xx_DFP 2.17.1
```

## 4. host 测试

目录：

```text
tests/host/
```

运行：

```powershell
powershell -ExecutionPolicy Bypass -File D:\stm32MyFramework\tests\host\build.ps1
```

当前结果：

```text
checks=30 failures=0
```

覆盖内容：

```text
bsp_err 字符串
bsp_err HAL 状态映射
bsp_check CRC-16 标准向量
bsp_check CRC 错误检测
bsp_log INFO 输出
bsp_log ERROR 输出
mod_gray 正常帧
mod_gray 8 通道数据
mod_gray 位置计算
mod_gray 200ms 超时
mod_gray 错误帧
```

CRC 标准向量：

```text
"123456789" → 0x29B1
```

测试编译选项：

```text
-std=c99 -Wall -Wextra -Werror -pedantic
```

## 5. F4 上板验证清单

连接：

```text
C 板 UART1 TX = PG14 → USB-TTL RX
C 板 UART1 RX = PG9  → USB-TTL TX
GND 共地
```

串口：

```text
115200 8N1
```

检查项：

```text
[ ] C 板供电正常
[ ] SWD 调试器连接正常
[ ] Keil 能识别 STM32F407IGHx
[ ] F4 工程下载成功
[ ] 复位后串口出现 [BOOT] boot f407
[ ] 之后每秒出现 [TICK] tick
[ ] tick 周期约 1 秒
```

当前状态：

```text
F4 实体板检查暂缓：当前没有 C 板，尚未执行；不能标记为“跑通”。
```

## 6. F4 调试器检查

Keil 当前调试配置：

```text
ST-Link Debugger
SWD
```

如果使用 DAPLink：

```text
Options for Target
→ Debug
→ CMSIS-DAP Debugger
```

如果下载失败：

```text
检查 ST-Link/DAPLink 连接
检查 SWDIO/SWCLK/GND/3.3V
检查 C 板供电
检查 BOOT0
检查 Keil 是否选择正确调试器
```

## 7. F1 应用层验证内容

F1 应用层会检查：

```text
初始化返回值
CAN 发送返回值
OLED 显示返回值
灰度帧格式
灰度 200ms 超时
电机控制返回值
```

异常时：

```text
记录 BSP_LOG_ERROR
无法继续时进入 APP_STATE_FAULT
```

## 8. CAN CRC 验证

应用层 CAN 遥测：

```text
0x100：8 字节状态数据
0x101：2 字节 CRC-16/CCITT-FALSE
```

CRC 计算范围：

```text
0x100 的 8 字节 data[0..7]
```

接收端应使用：

```c
bsp_check_crc16_verify(data, 8, received_crc);
```

当前没有实体 CAN 接收端自动测试，CRC 纯算法和错误检测由 host 测试覆盖。

## 9. 已知问题

```text
F4 因当前没有 C 板，实体板上电验证暂缓
F4 只完成 UART6 + TIM6 最小移植
F4 的 CAN/I2C/SPI/UART2 尚未实现 BSP
F1 USART 没有实现 DMA
F1 的 SPI DMA 中断错误路径没有额外日志
灰度传感器协议本身没有 CRC 字节
```

## 10. 暂缓验证

当前没有 C 板，暂时不执行；拿到 C 板后按以下步骤补测：

```text
1. 用 ST-Link/DAPLink 下载 f407_cboard_min
2. 确认 USART6 PG14/PG9 输出
3. 确认 TIM6 1ms tick 每 1 秒产生一次日志
4. 将结果更新到本文档
```
