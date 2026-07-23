# FreeRTOS Car

基于 STM32F103 和 FreeRTOS 的双电机小车学习工程，支持串口命令控制、编码器测速、PID 速度控制和 OLED 状态显示。

## 主要功能

- 前进、后退、左转、右转和停止控制
- USART1 单字节中断接收串口命令
- FreeRTOS 信号量与消息队列传递控制命令
- TIM1 双路 PWM 电机调速
- TIM2、TIM3 正交编码器测速
- 左右轮 PID 速度控制
- OLED 显示目标速度、运动方向和左右轮转速

## 串口命令

USART1 使用换行符结束一条命令。

| 命令 | 功能 |
| --- | --- |
| `F` | 前进 |
| `B` | 后退 |
| `L` | 左转 |
| `R` | 右转 |
| `S` | 停止 |
| `V<number>` | 设置目标速度，范围 0～100 |

示例：

```text
V60
F
S
```

每条命令后发送 `\r` 或 `\n`。

## FreeRTOS 任务

| 任务 | 作用 |
| --- | --- |
| `CommdTask` | 等待串口信号量，解析命令并写入消息队列 |
| `ControlTask` | 读取控制命令，更新运动状态和左右轮 PID 目标 |
| `DisplayTask` | 每 200 ms 刷新 OLED 状态和编码器速度 |

## 外设配置

| 外设 | 作用 | 引脚 |
| --- | --- | --- |
| USART1 | 蓝牙或串口命令 | PA9 TX、PA10 RX |
| TIM1 CH1 | 左/右电机 PWM 之一 | PA8 |
| TIM1 CH4 | 左/右电机 PWM 之一 | PA11 |
| TIM2 | 编码器输入 | PA0、PA1 |
| TIM3 | 编码器输入 | PA6、PA7 |
| I2C1 | OLED | PB8 SCL、PB9 SDA |
| GPIO | 电机方向 | PB12～PB15 |

具体左右轮和方向对应关系以 `Core/Src/car.c` 为准。

## 代码结构

```text
Core/Src/
├─ freertos.c       任务、队列、信号量及串口回调
├─ car.c            电机方向和 PWM 控制
├─ Encoder.c        编码器计数及 RPS 换算
├─ PID.c            PID 控制器
├─ OLED.c           OLED 驱动
├─ tim.c            PWM、编码器和时间基准
└─ usart.c          USART1 配置
```

## 构建

需要安装 Arm GNU Toolchain、CMake 和 Ninja。

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

Release 构建：

```powershell
cmake --preset Release
cmake --build --preset Release
```

## 调试提示

- 首次测试时架空车轮，并先验证 `S` 停止命令。
- 编码器参数 `ENCODER_COUNTS_PER_REV` 当前为 1560，需要与实际编码器和减速比一致。
- 串口命令速度值和编码器 RPS 的单位需要结合当前 PID 参数校准。
- 电机方向切换、串口异常恢复和长期运行稳定性仍需要在真实硬件上验证。
- 编译成功不代表电机方向、PID 参数和机械负载已经适配。
