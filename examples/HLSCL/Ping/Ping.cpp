/*
 * HLSCL Ping 示例
 * 测试总线上相应ID舵机是否就绪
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

    while (1) {
        int ID = hl.Ping(1);
        if (!hl.getLastError()) {
            printf("Servo ID: %d\n", ID);
            vTaskDelay(pdMS_TO_TICKS(100));
        } else {
            printf("Ping servo ID error!\n");
            vTaskDelay(pdMS_TO_TICKS(2000));
        }
    }
}
