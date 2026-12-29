# 阶段 01：分层框架与统一错误/日志

## 目标

把原有功能整理成适合考核的框架：

```text
Application / Module / BSP
统一错误码
统一日志
初始化失败不静默
通信超时明确返回
数据校验明确返回
```

## AI 参与的内容

1. 检查 Application 和 Module 是否直接调用 HAL；
2. 设计 `bsp_err_t` 错误码集合；
3. 增加 `bsp_err.c` 和 `bsp_err.h`；
4. 增加 `bsp_log.c` 和 `bsp_log.h`；
5. 将 HAL 状态映射为 BSP 错误码；
6. 修改 BSP 初始化和通信接口，使其返回 `bsp_err_t`；
7. 修改 Module 和 Application，检查并传递错误；
8. 在 `app_init()` 失败时记录日志并进入 FAULT；
9. 增加灰度格式错误和 200ms 超时；
10. 更新 Keil 工程文件和 include path。

## 产出

```text
bsp/common/inc/bsp_err.h
bsp/common/src/bsp_err.c
bsp/common/inc/bsp_log.h
bsp/common/src/bsp_log.c
```

涉及接口：

```text
bsp_tick_init
bsp_uart_write
bsp_uart2_start_receive
bsp_can_init
bsp_can_send
bsp_i2c_*
bsp_spi_*
bsp_pwm_init
bsp_encoder_init
mod_*_init
```

## 验证

```text
F1 Keil 构建：0 Error / 0 Warning
Application/Module 中没有 HAL 调用
host 测试覆盖错误码、日志和灰度模块
```

## 仍然存在的边界

```text
F1 USART1 当前以阻塞发送为主
F1 USART2 用于中断接收灰度
F4 当时还没有移植
```

## 学到的东西

```text
错误码不只是返回 0/1
初始化返回、HAL 错误映射和日志必须贯通
app 层如果不检查返回值，底层做得再好也会静默
```
