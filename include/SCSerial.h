/*
 * SCSerial.h
 * 飞特串行舵机硬件接口层程序
 * 日期: 2024.11.22
 * 作者: txl
 * ESP-IDF 移植版本
 */

#ifndef _SCSERIAL_H
#define _SCSERIAL_H

#include "driver/uart.h"
#include "esp_timer.h"
#include "SCS.h"

class SCSerial : public SCS
{
public:
	SCSerial();
	SCSerial(u8 End);
	SCSerial(u8 End, u8 Level);

	// ESP-IDF UART 初始化
	void initSerial(uart_port_t uart_num, int baud_rate, int tx_pin, int rx_pin);

protected:
	int writeSCS(unsigned char *nDat, int nLen);//输出nLen字节
	int readSCS(unsigned char *nDat, int nLen);//输入nLen字节
	int readSCS(unsigned char *nDat, int nLen, unsigned long TimeOut);
	int writeSCS(unsigned char bDat);//输出1字节
	void rFlushSCS();//
	void wFlushSCS();//

public:
	unsigned long IOTimeOut;//输入输出超时(ms)
	uart_port_t uartNum;//UART端口号
	bool initialized;
};

#endif
