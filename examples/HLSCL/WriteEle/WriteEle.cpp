/*
 * HLSCL WriteEle 示例
 * 恒力矩模式控制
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
    
    hl.TorqueMode(1); // 舵机ID1切换至恒力矩模式

    while (1) {
        // 正向旋转
        hl.WriteEle(1, 150, 50);
        vTaskDelay(pdMS_TO_TICKS(5000));
        
        // 停止
        hl.WriteEle(1, 0, 50);
        vTaskDelay(pdMS_TO_TICKS(2000));
        
        // 反向旋转
        hl.WriteEle(1, -150, 50);
        vTaskDelay(pdMS_TO_TICKS(5000));
        
        // 停止
        hl.WriteEle(1, 0, 50);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
