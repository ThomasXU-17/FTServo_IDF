/*
 * SCSCL Broadcast 示例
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
        // 舵机(广播)以最高速度V=150，加速度A=0，运行至P0=0位置
        sc.WritePos(0xfe, 0, 150, 0);
        vTaskDelay(pdMS_TO_TICKS(1500));

        // 舵机(广播)以最高速度V=150，加速度A=0，运行至P1=1023位置
        sc.WritePos(0xfe, 1023, 150, 0);
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}
