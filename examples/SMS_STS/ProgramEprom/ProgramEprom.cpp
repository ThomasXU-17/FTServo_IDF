/*
 * SMS_STS ProgramEprom 示例
 * 舵机参数编程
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

    printf("Programming EPROM...\n");
    sms_sts.unLockEprom(1);           // 打开EPROM保存功能
    sms_sts.writeByte(1, SMS_STS_ID, 2); // 修改ID为2
    sms_sts.LockEprom(2);             // 关闭EPROM保存功能
    printf("EPROM programmed!\n");

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
