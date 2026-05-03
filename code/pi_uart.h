//#ifndef CODE_PI_UART_H_
//#define CODE_PI_UART_H_
//
//#include "zf_common_headfile.h"
//
//// 数据包格式定义
//#define PKT_START1      0xAA
//#define PKT_START2      0x55
//#define PKT_END1        0x0D
//#define PKT_END2        0x0A
//#define PKT_LEN         8
//
//// 遥控数据
//typedef struct {
//    int16 speed;
//    int16 angle;
//    uint8 valid;
//} rc_data_t;
//
//
//
//// 函数声明
//void uart1_init(uint32 baud);
//void uart1_recv_callback(uint8_t *data, uint16_t len);
//uint8 uart1_get_data(rc_data_t *data);
//
//#endif
#ifndef CODE_PI_UART_H_
#define CODE_PI_UART_H_

#include "zf_common_headfile.h"

// 数据包格式定义
#define PKT_START1      0xAA
#define PKT_START2      0x55
#define PKT_END1        0x0D
#define PKT_END2        0x0A
#define PKT_LEN         8

// 遥控数据
typedef struct {
    int16 speed;
    int16 angle;
    uint8 valid;
} rc_data_t;

// 函数声明
void uart1_init(uint32 baud);
void uart1_poll_handler(void);  // 新增：轮询处理函数
uint8 uart1_get_data(rc_data_t *data);

#endif
