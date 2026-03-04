/*
 * SCSCL WritePWM 示例
 * 恒力矩（PWM）模式控制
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

SCSCL sc;

extern "C" void app_main(void)
{
    sc.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    vTaskDelay(pdMS_TO_TICKS(1000));

    while (1) {
        // 正向旋转
        sc.WritePWM(1, 1000);
        vTaskDelay(pdMS_TO_TICKS(2000));
        
        // 停止
        sc.WritePWM(1, 0);
        vTaskDelay(pdMS_TO_TICKS(2000));
        
        // 反向旋转
        sc.WritePWM(1, -1000);
        vTaskDelay(pdMS_TO_TICKS(2000));
        
        // 停止
        sc.WritePWM(1, 0);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
