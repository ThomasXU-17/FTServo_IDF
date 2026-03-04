/*
 * HLSCL WriteSpe 示例
 * 恒速模式控制
 * ESP-IDF 版本
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "FTServo.h"

#define SERVO_UART_NUM    UART_NUM_1
#define SERVO_BAUDRATE    1000000
#define SERVO_TX_PIN      17
#define SERVO_RX_PIN      18

HLSCL hl;

extern "C" void app_main(void)
{
    hl.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    vTaskDelay(pdMS_TO_TICKS(1000));
    
    hl.WheelMode(1); // 舵机ID1切换至恒速模式

    while (1) {
        // 正向旋转
        hl.WriteSpe(1, 60, 50);
        vTaskDelay(pdMS_TO_TICKS(5000));
        
        // 停止
        hl.WriteSpe(1, 0, 50);
        vTaskDelay(pdMS_TO_TICKS(2000));
        
        // 反向旋转
        hl.WriteSpe(1, -60, 50);
        vTaskDelay(pdMS_TO_TICKS(5000));
        
        // 停止
        hl.WriteSpe(1, 0, 50);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
