/*
 * HLSCL CalibrationOfs 示例
 * 中位校准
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

    printf("Starting calibration...\n");
    hl.CalibrationOfs(1);
    printf("Calibration done!\n");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
