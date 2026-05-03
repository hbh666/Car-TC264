//#include "pi_uart.h"
//
//static rc_data_t rc = {0, 0, 0};
//static uint8 buf[PKT_LEN];
//static uint8 idx = 0;
//static uint8 state = 0;
//
//void uart1_init(uint32 baud)
//{
//    // TX = P022, RX = P15_5
//    uart_init(UART_1, 115200, UART1_TX_P02_2, UART1_RX_P15_5);
//
//
//    state = 0;
//    idx = 0;
//    rc.valid = 0;
//}
//
//void uart1_recv_callback(uint8_t *data, uint16_t len)
//{
//    for(uint16 i = 0; i < len; i++)
//    {
//        uint8 d = data[i];
//
//        switch(state)
//        {
//            case 0: if(d == PKT_START1) { buf[0] = d; idx = 1; state = 1; } break;
//            case 1: if(d == PKT_START2) { buf[1] = d; idx = 2; state = 2; }
//                    else state = 0; break;
//            case 2: buf[idx++] = d; if(idx == 6) state = 3; break;
//            case 3: buf[idx++] = d; state = (d == PKT_END1) ? 4 : 0; break;
//            case 4: buf[idx++] = d;
//                    if(d == PKT_END2 && idx == PKT_LEN) {
//                        rc.speed = (int16)(buf[2] | (buf[3] << 8));
//                        rc.angle = (int16)(buf[4] | (buf[5] << 8));
//                        rc.valid = 1;
//                    }
//                    state = 0; break;
//            default: state = 0; break;
//        }
//    }
//}
//
//uint8 uart1_get_data(rc_data_t *data)
//{
//    if(rc.valid) {
//        *data = rc;
//        rc.valid = 0;
//        return 1;
//    }
//    return 0;
//}
#include "pi_uart.h"

static rc_data_t rc = {0, 0, 0};
static uint8 buf[PKT_LEN];
static uint8 idx = 0;
static uint8 state = 0;

void uart1_init(uint32 baud)
{
    // 初始化串口（中断默认关闭）
    uart_init(UART_1, 115200, UART1_TX_P02_2, UART1_RX_P15_5);

    // 重置状态
    state = 0;
    idx = 0;
    rc.valid = 0;
}

// 轮询处理函数，需要在主循环中周期调用
void uart1_poll_handler(void)
{
    uint8 d;

    // 轮询检查是否有数据
    while(uart_query_byte(UART_1, &d))
    {
        // 状态机解析
        switch(state)
        {
            case 0:
                if(d == PKT_START1) {
                    buf[0] = d;
                    idx = 1;
                    state = 1;
                }
                break;

            case 1:
                if(d == PKT_START2) {
                    buf[1] = d;
                    idx = 2;
                    state = 2;
                } else {
                    state = 0;  // 帧头错误，重置
                }
                break;

            case 2:
                buf[idx++] = d;
                if(idx == 6) state = 3;
                break;

            case 3:
                buf[idx++] = d;
                state = (d == PKT_END1) ? 4 : 0;
                break;

            case 4:
                buf[idx++] = d;
                if(d == PKT_END2 && idx == PKT_LEN) {
                    // 小端模式解析
                    rc.speed = (int16)(buf[2] | (buf[3] << 8));
                    rc.angle = (int16)(buf[4] | (buf[5] << 8));
                    rc.valid = 1;
                }
                state = 0;  // 重置状态机
                break;

            default:
                state = 0;
                break;
        }
    }
}

uint8 uart1_get_data(rc_data_t *data)
{
    if(rc.valid) {
        *data = rc;
        rc.valid = 0;
        return 1;
    }
    return 0;
}
