#ifndef ORANGE_PI_UART_H
#define ORANGE_PI_UART_H

#include "zf_common_headfile.h"

// 缓冲区配置
#define UART3_RX_BUFFER_SIZE    256     // 接收缓冲区大小（根据实际需求调整）
#define UART3_PACKET_TIMEOUT_MS 10      // 数据包超时时间（毫秒）

// 函数声明
void uart3_init(uint32 baudrate);                       // 初始化UART3
uint16 uart3_read_data(uint8 *buffer, uint16 max_len);  // 读取接收到的数据
uint16 uart3_available(void);                           // 获取缓冲区中可用数据长度
void uart3_clear_buffer(void);                          // 清空接收缓冲区
void uart3_receive_callback(void);                      // 串口接收回调函数（在中断中调用）

#endif
