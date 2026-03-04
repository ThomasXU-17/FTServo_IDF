/*
 * FTServo.h
 * 飞特串行舵机 ESP-IDF 组件统一头文件
 * 
 * 使用方法:
 * #include "FTServo.h"
 * 
 * SMS_STS servo;  // 或 SCSCL, HLSCL
 * servo.initSerial(UART_NUM_1, 1000000, TX_PIN, RX_PIN);
 * servo.WritePosEx(1, 2048, 1000, 50);
 */

#ifndef _FTSERVO_H
#define _FTSERVO_H

#include "SMS_STS.h"
#include "SCSCL.h"
#include "HLSCL.h"

#endif
