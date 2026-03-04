/*
 * HLSCL SyncRead 示例
 * 同步读指令，回读多个舵机的位置与速度信息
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

uint8_t ID[] = {1, 2};
uint8_t rxPacket[4];

extern "C" void app_main(void)
{
    hl.initSerial(SERVO_UART_NUM, SERVO_BAUDRATE, SERVO_TX_PIN, SERVO_RX_PIN);
    hl.syncReadBegin(sizeof(ID), sizeof(rxPacket), 5);
    vTaskDelay(pdMS_TO_TICKS(1000));

    while (1) {
        hl.syncReadPacketTx(ID, sizeof(ID), HLSCL_PRESENT_POSITION_L, sizeof(rxPacket));
        
        for (uint8_t i = 0; i < sizeof(ID); i++) {
            if (!hl.syncReadPacketRx(ID[i], rxPacket)) {
                printf("ID: %d sync read error!\n", ID[i]);
                continue;
            }
            int16_t Position = hl.syncReadRxPacketToWrod(15);
            int16_t Speed = hl.syncReadRxPacketToWrod(15);
            printf("ID: %d Position: %d Speed: %d\n", ID[i], Position, Speed);
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
