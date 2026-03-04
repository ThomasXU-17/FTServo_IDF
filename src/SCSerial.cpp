/*
 * SCSerial.cpp
 * 飞特串行舵机硬件接口层程序
 * 日期: 2024.4.2
 * 作者: txl
 * ESP-IDF 移植版本
 */

#include "SCSerial.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// 获取当前时间(毫秒)
static inline unsigned long millis()
{
	return (unsigned long)(esp_timer_get_time() / 1000);
}

SCSerial::SCSerial()
{
	IOTimeOut = 10;
	uartNum = UART_NUM_1;
	initialized = false;
}

SCSerial::SCSerial(u8 End):SCS(End)
{
	IOTimeOut = 10;
	uartNum = UART_NUM_1;
	initialized = false;
}

SCSerial::SCSerial(u8 End, u8 Level):SCS(End, Level)
{
	IOTimeOut = 10;
	uartNum = UART_NUM_1;
	initialized = false;
}

void SCSerial::initSerial(uart_port_t uart_num, int baud_rate, int tx_pin, int rx_pin)
{
	uartNum = uart_num;
	
	uart_config_t uart_config = {
		.baud_rate = baud_rate,
		.data_bits = UART_DATA_8_BITS,
		.parity = UART_PARITY_DISABLE,
		.stop_bits = UART_STOP_BITS_1,
		.flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
		.rx_flow_ctrl_thresh = 0,
		.source_clk = UART_SCLK_DEFAULT,
		.flags = {0},
	};
	
	// 配置UART参数
	uart_param_config(uartNum, &uart_config);
	
	// 设置UART引脚
	uart_set_pin(uartNum, tx_pin, rx_pin, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
	
	// 安装UART驱动
	uart_driver_install(uartNum, 256, 256, 0, NULL, 0);
	
	initialized = true;
}

int SCSerial::readSCS(unsigned char *nDat, int nLen, unsigned long TimeOut)
{
	if(!initialized) return 0;
	
	int Size = 0;
	unsigned long t_begin = millis();
	unsigned long t_user;
	
	while(Size < nLen){
		int available = 0;
		uart_get_buffered_data_len(uartNum, (size_t*)&available);
		
		if(available > 0){
			int toRead = (nLen - Size) < available ? (nLen - Size) : available;
			int readLen = uart_read_bytes(uartNum, nDat + Size, toRead, 0);
			if(readLen > 0){
				Size += readLen;
			}
		}
		
		if(Size >= nLen){
			break;
		}
		
		t_user = millis() - t_begin;
		if(t_user > TimeOut){
			break;
		}
		
		// 短暂延时避免忙等
		vTaskDelay(1);
	}
	return Size;
}

int SCSerial::readSCS(unsigned char *nDat, int nLen)
{
	if(!initialized) return 0;
	
	int Size = 0;
	unsigned long t_begin = millis();
	unsigned long t_user;
	
	while(Size < nLen){
		int available = 0;
		uart_get_buffered_data_len(uartNum, (size_t*)&available);
		
		if(available > 0){
			int toRead = (nLen - Size) < available ? (nLen - Size) : available;
			int readLen = uart_read_bytes(uartNum, nDat + Size, toRead, 0);
			if(readLen > 0){
				Size += readLen;
				t_begin = millis(); // 收到数据后重置超时
			}
		}
		
		if(Size >= nLen){
			break;
		}
		
		t_user = millis() - t_begin;
		if(t_user > IOTimeOut){
			break;
		}
		
		// 短暂延时避免忙等
		vTaskDelay(1);
	}
	return Size;
}

int SCSerial::writeSCS(unsigned char *nDat, int nLen)
{
	if(!initialized || nDat == NULL){
		return 0;
	}
	return uart_write_bytes(uartNum, (const char*)nDat, nLen);
}

int SCSerial::writeSCS(unsigned char bDat)
{
	if(!initialized){
		return 0;
	}
	return uart_write_bytes(uartNum, (const char*)&bDat, 1);
}

void SCSerial::rFlushSCS()
{
	if(!initialized) return;
	uart_flush_input(uartNum);
}

void SCSerial::wFlushSCS()
{
	if(!initialized) return;
	uart_wait_tx_done(uartNum, pdMS_TO_TICKS(100));
}
