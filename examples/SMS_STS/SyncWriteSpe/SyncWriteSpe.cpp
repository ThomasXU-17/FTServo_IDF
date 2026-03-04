/*
 * SMS_STS SyncWriteSpe 示例
 * 同步写多个舵机速度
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
int16_t Speed[2];
uint8_t ACC[2];

extern "C" void app_main(void)
{
    sms_sts.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    vTaskDelay(pdMS_TO_TICKS(1000));

    sms_sts.WheelMode(1);
    sms_sts.WheelMode(2);
    
    ID[0] = 1;
    ID[1] = 2;
    ACC[0] = 50;
    ACC[1] = 50;

    while (1) {
        // 正向旋转
        Speed[0] = 60;
        Speed[1] = 60;
        sms_sts.SyncWriteSpe(ID, 2, Speed, ACC);
        vTaskDelay(pdMS_TO_TICKS(5000));

        // 停止
        Speed[0] = 0;
        Speed[1] = 0;
        sms_sts.SyncWriteSpe(ID, 2, Speed, ACC);
        vTaskDelay(pdMS_TO_TICKS(2000));
        
        // 反向旋转
        Speed[0] = -60;
        Speed[1] = -60;
        sms_sts.SyncWriteSpe(ID, 2, Speed, ACC);
        vTaskDelay(pdMS_TO_TICKS(5000));

        // 停止
        Speed[0] = 0;
        Speed[1] = 0;
        sms_sts.SyncWriteSpe(ID, 2, Speed, ACC);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
