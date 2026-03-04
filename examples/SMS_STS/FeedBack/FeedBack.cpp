/*
 * SMS_STS FeedBack 示例
 * 回读舵机反馈参数：位置、速度、负载、电压、温度、移动状态、电流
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
        sms_sts.FeedBack(1);
        if (!sms_sts.getLastError()) {
            int Pos = sms_sts.ReadPos(-1);
            int Speed = sms_sts.ReadSpeed(-1);
            int Load = sms_sts.ReadLoad(-1);
            int Voltage = sms_sts.ReadVoltage(-1);
            int Temper = sms_sts.ReadTemper(-1);
            int Move = sms_sts.ReadMove(-1);
            int Current = sms_sts.ReadCurrent(-1);
            
            printf("Position: %d\n", Pos);
            printf("Speed: %d\n", Speed);
            printf("Load: %d\n", Load);
            printf("Voltage: %d\n", Voltage);
            printf("Temper: %d\n", Temper);
            printf("Move: %d\n", Move);
            printf("Current: %d\n", Current);
            printf("---\n");
            vTaskDelay(pdMS_TO_TICKS(100));
        } else {
            printf("FeedBack error!\n");
            vTaskDelay(pdMS_TO_TICKS(500));
        }
    }
}
