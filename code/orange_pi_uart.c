#include "zf_common_headfile.h"
#include "orange_pi_uart.h"

typedef struct{
        uint8_t buffer[UART3_RX_BUFFER_SIZE];
        volatile uint16_t head;//写入位置
        volatile uint16_t tail;//读取位置
}ring_buffer_t;

static ring_buffer_t uart3_rx_buffer = {0};
//static volatile uint32 last_receive_time = 0;


//初始化UART3
void uart3_init(uint32 baudrate)
{
    uart_init(UART_3, baudrate, UART3_TX_P15_6,  UART3_RX_P15_7);
    uart3_clear_buffer();
}

//清空缓冲区
void uart3_clear_buffer(void)
{
    interrupt_global_disable();//失能全局中断
    uart3_rx_buffer.head = 0;
    uart3_rx_buffer.tail = 0;
    //last_receive_time = 0;
    interrupt_global_enable(0);//使能全局中断
}

//获取缓冲区的数据长度
uint16_t uart3_avaliable(void)
{
    uint16 len = 0;
    interrupt_global_disable();//失能全局中断
    if(uart3_rx_buffer.head >= uart3_rx_buffer.tail){
        len = uart3_rx_buffer.head - uart3_rx_buffer.tail;
    }else{
        len = UART3_RX_BUFFER_SIZE - uart3_rx_buffer.tail + uart3_rx_buffer.head;
    }
    interrupt_global_enable(0);//使能全局中断
    return len;
}

//读取数据到缓冲区，并发返回读取的字节数
uint16 uart3_read_data(uint8_t* buffer , uint16_t max_len)
{
    uint16 i;
    uint16 read_count = 0;
    interrupt_global_disable();//失能全局中断
    for(i = 0; i < max_len ; i++){
        if(uart3_rx_buffer.tail != uart3_rx_buffer.head){
            buffer[i] = uart3_rx_buffer.buffer[uart3_rx_buffer.tail];
            uart3_rx_buffer.tail = (uart3_rx_buffer.tail + 1 ) % UART3_RX_BUFFER_SIZE;
            read_count++;
        }else{
            break;
        }
    }
    interrupt_global_enable(0);//使能全局中断
    return read_count;
}

//串口接收回调函数
void uart3_receive_callback(void)
{
    uint8 data;
    uint16 next_head;

    //从硬件缓冲区读取所有可用数据
    while(uart_query_byte(UART_3, &data)){
        next_head = (uart3_rx_buffer.head +1) % UART3_RX_BUFFER_SIZE;
        //防止缓冲区溢出（若溢出则丢弃最久的数据)
        if(next_head == uart3_rx_buffer.tail){
            uart3_rx_buffer.tail = (uart3_rx_buffer.tail + 1) % UART3_RX_BUFFER_SIZE;
        }

        //存储数据
        uart3_rx_buffer.buffer[uart3_rx_buffer.head] = data;
        uart3_rx_buffer.head = next_head;
    }
}


//解析接收到的数据
void process_received_data(uint8* data, uint16 len)
{
    if(data != 0){
        gpio_set_level(P00_7, 0);
    }

}


















