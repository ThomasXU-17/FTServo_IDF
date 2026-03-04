/*
 * SCSCL RegWritePos 示例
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

SCSCL sc;

extern "C" void app_main(void)
{
    sc.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    vTaskDelay(pdMS_TO_TICKS(1000));

    while (1) {
        // 舵机(ID1/ID2)异步写至P1=1023位置
        sc.RegWritePos(1, 1023, 150, 0);
        sc.RegWritePos(2, 1023, 150, 0);
        sc.RegWriteAction();
        vTaskDelay(pdMS_TO_TICKS(1500));

        // 舵机(ID1/ID2)异步写至P0=0位置
        sc.RegWritePos(1, 0, 150, 0);
        sc.RegWritePos(2, 0, 150, 0);
        sc.RegWriteAction();
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}
