/*
 * SMS_STS RegWritePos 示例
 * 异步写位置指令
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

SMS_STS sms_sts;

extern "C" void app_main(void)
{
    sms_sts.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    vTaskDelay(pdMS_TO_TICKS(1000));

    while (1) {
        // 舵机(ID1/ID2)异步写至P1=4095位置
        sms_sts.RegWritePosEx(1, 4095, 60, 50);
        sms_sts.RegWritePosEx(2, 4095, 60, 50);
        sms_sts.RegWriteAction();
        vTaskDelay(pdMS_TO_TICKS(1500));

        // 舵机(ID1/ID2)异步写至P0=0位置
        sms_sts.RegWritePosEx(1, 0, 60, 50);
        sms_sts.RegWritePosEx(2, 0, 60, 50);
        sms_sts.RegWriteAction();
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}
