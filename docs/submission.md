# 提交检查表

## 1. 当前完成情况

### 代码

```text
[x] C 语言
[x] Application / Module / BSP / Port
[x] Application 和 Module 不直接调用 HAL
[x] UART 阻塞 + 中断
[x] CAN 阻塞 + 中断
[x] I2C 阻塞 + 中断
[x] SPI 阻塞 + DMA
[x] 统一 bsp_err_t
[x] 统一 bsp_log
[x] 初始化失败返回
[x] 通信错误和超时返回
[x] 灰度格式校验和时间超时
[x] CRC-16 公共校验
[x] CAN 遥测 CRC 帧
[x] F1 完整工程
[x] F4 最小工程
[x] F1/F4 驱动分目录
[x] host 测试
```

### 硬件验证

```text
[x] F1 编译通过
[x] F4 编译通过
[x] STM32F4xx DFP 2.17.1 已安装
[ ] F4 实体 C 板 UART6 输出验证
[ ] F4 实体 C 板 TIM6 1ms tick 验证
```

F4 实体板验证因当前没有 C 板暂缓；代码和编译完成，但不能标记为“跑通”。

### 文档

```text
[x] README.md
[x] docs/README.md
[x] docs/architecture.md
[x] docs/interfaces.md
[x] docs/porting.md
[x] docs/testing.md
[x] docs/hardware.md
[x] docs/decisions.md
[x] docs/code-review.md
[x] docs/submission.md
[x] docs/阻塞中断DMA说明.docx
[x] ai-sessions/
```

### Git

```text
[x] 本地 Git 仓库
[x] .gitignore
[x] GitHub 远程仓库
[x] 推送到 GitHub
[x] 保留完整提交历史
```

GitHub 公开仓库：<https://github.com/youziyuze/stm32MyFramework>

## 2. 提交前还需要做

### 2.1 F4 上板（当前无 C 板，暂缓）

拿到 C 板后再执行：

1. 连接 ST-Link 或 DAPLink；
2. 连接 C 板 UART1；
3. 下载：
   ```text
   examples/f407_cboard_min/MDK-ARM/f407_cboard_min.uvprojx
   ```
4. 确认串口：
   ```text
   [BOOT] boot f407
   [TICK] tick
   ```
5. 更新 `docs/testing.md` 和本清单。

### 2.2 GitHub

已创建公开仓库并推送：

<https://github.com/youziyuze/stm32MyFramework>

后续如有更新：

```powershell
cd D:\stm32MyFramework
git push origin main
```

推送后记录：

```text
最终 commit SHA：<填写>
仓库地址：<填写>
```

### 2.3 提交 Issue

在考核仓库 Issue 模板中填写：

```text
姓名
仓库链接
最终 commit SHA
完成内容
```

## 3. Issue 内容草稿

```markdown
姓名：<待填>
仓库链接：<待填>
最终 commit SHA：<待填>

完成内容：
- C 语言，Application / Module / BSP / Port 分层；Application 和 Module 不直接调用 HAL；
- 封装 UART、CAN、I2C、SPI，每个外设至少支持两种方式；
- UART：阻塞 + 中断；CAN：阻塞 + 中断；I2C：阻塞 + 中断；SPI：阻塞 + DMA；
- 统一 bsp_err_t 错误码和 bsp_log 日志接口；
- 初始化失败、通信超时、数据格式失败均有明确返回值；
- 增加 CRC-16/CCITT-FALSE 数据校验，CAN 遥测包含 CRC 帧；
- 增加 host 单元测试；
- STM32F103C8T6 完整工程；
- STM32F407IGH6 C 板最小移植（USART6 + TIM6，待实体板最终验证）；
- 文档在 docs/，AI 使用记录在 ai-sessions/。
```

## 4. 不需要提交的内容

构建产物由 `.gitignore` 忽略：

```text
*.o
*.d
*.axf
*.hex
*.bin
*.map
*.lst
*.uvoptx
*.uvguix.*
tests/host/*.exe
```

## 5. 当前结论

```text
代码和文档主体完成
host 测试通过
F4 编译通过
F4 实体板上电验证暂缓（当前无 C 板）
GitHub 已推送
```

如果按“必须实际跑通另一块板”的严格标准，F4 上板验证暂缓意味着该项只能算代码和编译完成，不能算最终验收完成。
