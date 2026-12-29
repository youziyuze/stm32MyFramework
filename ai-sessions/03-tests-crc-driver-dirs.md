# 阶段 03：驱动分目录、host 测试和 CRC-16

## 目标

补齐代码质量项：

```text
F1/F4 驱动统一分目录
host 测试
CRC-16 数据校验
```

## AI 参与的内容

1. 将 F1 的 8 个 BSP 源文件移动到 `bsp/port/stm32f1xx`；
2. 重命名为 `bsp_*_f1.c`；
3. 修改 F1 Keil 工程中的源文件路径和显示名称；
4. 新增 `bsp_check.c` 和 `bsp_check.h`；
5. 实现 CRC-16/CCITT-FALSE；
6. 增加 `bsp_check_crc16_verify`；
7. 在 `app_comm_100ms()` 中发送 CRC 帧；
8. 新增 `tests/host` 测试；
9. 使用模块自带的协议格式修正测试数据；
10. 运行测试并修正测试期望值。

## F1 端口目录

```text
bsp/port/stm32f1xx/
  bsp_uart_f1.c
  bsp_pwm_f1.c
  bsp_encoder_f1.c
  bsp_gpio_f1.c
  bsp_tick_f1.c
  bsp_can_f1.c
  bsp_i2c_f1.c
  bsp_spi_f1.c
```

F4：

```text
bsp/port/stm32f4xx/
  bsp_uart_f4.c
  bsp_tick_f4.c
```

## host 测试

新增：

```text
tests/host/test_main.c
tests/host/build.ps1
```

运行：

```powershell
powershell -ExecutionPolicy Bypass -File D:\stm32MyFramework\tests\host\build.ps1
```

结果：

```text
checks=30 failures=0
```

覆盖：

```text
bsp_err
bsp_check
bsp_log
mod_gray
```

## CRC

```text
算法：CRC-16/CCITT-FALSE
标准向量：123456789 → 0x29B1
```

应用层 CAN 遥测：

```text
0x100：状态数据
0x101：CRC 帧
```

## 调试过程

第一次 host 测试失败，原因是测试帧格式写成了：

```text
$A,0:1:2:...
```

实际灰度协议是：

```text
$A,x1:0,x2:1,...#
```

修正测试帧后，解析通过。位置期望也根据实际权重重新计算。

## 验证

```text
F1 构建：0 Error / 0 Warning
F4 构建：0 Error / 0 Warning
host 测试：30 项检查通过
```

## 学到的东西

```text
PC 端测试可以把纯逻辑和硬件分开验证
协议格式必须按设备实际输出
CRC 需要固定多项式、初值和测试向量
```
