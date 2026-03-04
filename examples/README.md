# FTServo_IDF 示例

本目录包含从 FTServo_Arduino 库迁移过来的 ESP-IDF 版本示例代码。

## 目录结构

```
examples/
├── SMS_STS/          # SMS_STS 系列舵机示例
│   ├── Broadcast/    # 广播控制
│   ├── CalibrationOfs/  # 中位校准
│   ├── FeedBack/     # 反馈读取
│   ├── Ping/         # Ping测试
│   ├── ProgramEprom/ # EPROM编程
│   ├── RegWritePos/  # 异步写位置
│   ├── SyncRead/     # 同步读
│   ├── SyncWritePos/ # 同步写位置
│   ├── SyncWriteSpe/ # 同步写速度
│   ├── WritePos/     # 位置控制
│   └── WriteSpe/     # 恒速模式
├── SCSCL/            # SCSCL 系列舵机示例
│   ├── Broadcast/
│   ├── FeedBack/
│   ├── Ping/
│   ├── ProgramEprom/
│   ├── RegWritePos/
│   ├── SyncWritePos/
│   ├── WritePos/
│   └── WritePWM/     # PWM模式
└── HLSCL/            # HLSCL 系列舵机示例
    ├── Broadcast/
    ├── CalibrationOfs/
    ├── FeedBack/
    ├── Ping/
    ├── ProgramEprom/
    ├── RegWritePos/
    ├── SyncRead/
    ├── SyncWritePos/
    ├── SyncWriteSpe/
    ├── WriteEle/     # 恒力矩模式
    ├── WritePos/
    └── WriteSpe/
```

## 使用方法

1. 选择需要的示例代码文件（如 `SMS_STS/WritePos/WritePos.cpp`）
2. 将示例代码复制到您的项目 `main/` 目录下
3. 修改 UART 引脚配置以匹配您的硬件：as

```cpp
#define SERVO_UART_NUM    UART_NUM_1
#define SERVO_BAUDRATE    1000000
#define SERVO_TX_PIN      37   // 根据实际接线修改
#define SERVO_RX_PIN      38   // 根据实际接线修改
```

4. 编译并烧录：

```bash
idf.py build
idf.py flash monitor
```

## Arduino → ESP-IDF 转换说明

| Arduino 语法 | ESP-IDF 语法 |
|-------------|--------------|
| `Serial1.begin(baud)` | `servo.initSerial(UART_NUM_1, baud, tx, rx)` |
| `delay(ms)` | `vTaskDelay(pdMS_TO_TICKS(ms))` |
| `Serial.println(x)` | `printf("%d\\n", x)` |
| `void setup() / void loop()` | `extern "C" void app_main() { ... while(1) {...} }` |

## 注意事项

- 这些示例文件为独立的 `.cpp` 文件，不会被 FTServo_IDF 组件自动编译
- 使用时请将示例代码复制到您项目的 `main/` 目录，或将其内容整合到您现有的代码中
- 确保 CMakeLists.txt 中正确引用了 FTServo_IDF 组件
