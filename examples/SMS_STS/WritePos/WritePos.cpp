/*
 * SMS_STS WritePos 示例
 * ESP-IDF 版本
 */

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "FTServo.h"

// UART 配置
#define SERVO_UART_NUM    UART_NUM_1
#define SERVO_BAUDRATE    1000000
#define SERVO_TX_PIN      17
#define SERVO_RX_PIN      18

SMS_STS sms_sts;

extern "C" void app_main(void)
{
    // 初始化舵机串口
    sms_sts.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    vTaskDelay(pdMS_TO_TICKS(1000));

    while (1) {
        // 舵机(ID1)以最高速度V=2400，加速度A=50，运行至P1=4095位置
        sms_sts.WritePosEx(1, 4095, 2400, 50);
        vTaskDelay(pdMS_TO_TICKS(1500));

        // 舵机(ID1)以最高速度V=2400，加速度A=50，运行至P0=0位置
        sms_sts.WritePosEx(1, 0, 2400, 50);
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}
