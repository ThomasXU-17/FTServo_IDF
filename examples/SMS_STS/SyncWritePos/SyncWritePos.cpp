/*
 * SMS_STS SyncWritePos 示例
 * 同步写多个舵机位置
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

uint8_t ID[2];
int16_t Position[2];
uint16_t Speed[2];
uint8_t ACC[2];

extern "C" void app_main(void)
{
    sms_sts.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    vTaskDelay(pdMS_TO_TICKS(1000));

    ID[0] = 1;
    ID[1] = 2;
    Speed[0] = 60;
    Speed[1] = 60;
    ACC[0] = 50;
    ACC[1] = 50;

    while (1) {
        // 舵机(ID1/ID2)同步写至P1=4095位置
        Position[0] = 4095;
        Position[1] = 4095;
        sms_sts.SyncWritePosEx(ID, 2, Position, Speed, ACC);
        vTaskDelay(pdMS_TO_TICKS(1500));

        // 舵机(ID1/ID2)同步写至P0=0位置
        Position[0] = 0;
        Position[1] = 0;
        sms_sts.SyncWritePosEx(ID, 2, Position, Speed, ACC);
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}
