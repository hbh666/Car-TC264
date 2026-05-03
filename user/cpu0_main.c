///*********************************************************************************************************************
//* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
//* Copyright (c) 2022 SEEKFREE 逐飞科技
//*
//* 本文件是 TC264 开源库的一部分
//*
//* TC264 开源库 是免费软件
//* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
//* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
//*
//* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
//* 甚至没有隐含的适销性或适合特定用途的保证
//* 更多细节请参见 GPL
//*
//* 您应该在收到本开源库的同时收到一份 GPL 的副本
//* 如果没有，请参阅<https://www.gnu.org/licenses/>
//*
//* 额外注明：
//* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
//* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
//* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
//* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
//*
//* 文件名称          cpu0_main
//* 公司名称          成都逐飞科技有限公司
//* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
//* 开发环境          ADS v1.8.0
//* 适用平台          TC264D
//* 店铺链接          https://seekfree.taobao.com/
//*
//* 修改记录
//* 日期              作者                备注
//* 2022-09-15       pudding            first version
//********************************************************************************************************************/
//#include "zf_common_headfile.h"
//#pragma section all "cpu0_dsram"
//// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU0的RAM中
//
//// *************************** 例程硬件连接说明 ***************************
//// 核心板正常供电即可 无需额外连接
//
//
//// *************************** 例程测试说明 ***************************
//// 1.核心板烧录完成本例程，完成上电
//// 2.使用万用表检测 PWM_CHx 对应的通道，会看到电压变化
//// 2.使用示波器检测 PWM_CHx 对应的通道，会看到脉宽变化
//// 如果发现现象与说明严重不符 请参照本文件最下方 例程常见问题说明 进行排查
//
//// **************************** 代码区域 ****************************
//#define CHANNEL_NUMBER          (4)
//#define PIT0                            (CCU60_CH0 )
//#define PWM_CH1                 (ATOM1_CH5_P20_9)
//#define PWM_CH2                 (ATOM0_CH7_P20_8)
//#define PWM_CH3                 (ATOM0_CH3_P21_5)
//#define PWM_CH4                 (ATOM0_CH2_P21_4)
//#define PWM_CH5                 (ATOM0_CH1_P33_9)
//
//int16 duty = 0;
//int16 duty_temp = 0;
//uint8 channel_index = 0;
//pwm_channel_enum channel_list[CHANNEL_NUMBER] = {PWM_CH1, PWM_CH2, PWM_CH3, PWM_CH5};
//
//int core0_main(void)
//{
//    clock_init();                   // 获取时钟频率<务必保留>
//    debug_init();                   // 初始化默认调试串口
//    // 此处编写用户代码 例如外设初始化代码等
//
////    pwm_init(PWM_CH1, 17000, 0);                                                // 初始化 PWM 通道 频率 17KHz 初始占空比 0%
////    pwm_init(PWM_CH2, 17000, 0);                                                // 初始化 PWM 通道 频率 17KHz 初始占空比 0%
////    pwm_init(PWM_CH3, 17000, 0);                                                // 初始化 PWM 通道 频率 17KHz 初始占空比 0%
////    pwm_init(PWM_CH4, 17000, 0);                                                // 初始化 PWM 通道 频率 17KHz 初始占空比 0%
////    pwm_init(PWM_CH5, 17000, 0);                                                // 初始化 PWM 通道 频率 17KHz 初始占空比 0%
//    uart_init(UART_3, 115200, UART3_TX_P15_6, UART3_RX_P15_7);
//    pit_ms_init(PIT0, 10);
//    // 此处编写用户代码 例如外设初始化代码等
//    cpu_wait_event_ready();         // 等待所有核心初始化完毕
//    IFX_INTERRUPT(cc60_pit_ch0_isr, 0, CCU6_0_CH0_ISR_PRIORITY)
//    {
//        interrupt_global_enable(0);                     // 开启中断嵌套
//        pit_clear_flag(CCU60_CH0);
//
//        encoder_data_quaddec = encoder_get_count(ENCODER_QUADDEC);                  // 获取编码器计数
//        encoder_data_dir = encoder_get_count(ENCODER_DIR);                          // 获取编码器计数
//
//        encoder_clear_count(ENCODER_QUADDEC);                                       // 清空编码器计数
//        encoder_clear_count(ENCODER_DIR);                                           // 清空编码器计数
//    }
//    while (TRUE)
//    {
////        // 此处编写需要循环执行的代码
////
////        for(duty = 0; duty <= PWM_DUTY_MAX / 2; duty ++)                        // 输出占空比递增到 50%
////        {
////			// 呼吸流水灯
////            for(channel_index = 0; channel_index < CHANNEL_NUMBER; channel_index++)
////            {
////                duty_temp = (duty + channel_index * PWM_DUTY_MAX / 8) % (PWM_DUTY_MAX / 2) + (PWM_DUTY_MAX / 2);
////                pwm_set_duty(channel_list[channel_index], duty_temp);           // 更新对应通道占空比
////            }
////            system_delay_us(200);
////        }
//
//        // 此处编写需要循环执行的代码
//        motor_test(10);
//    }
//
//
//}
//
//#pragma section all restore
//// **************************** 代码区域 ****************************
//
//// *************************** 例程常见问题说明 ***************************
//// 遇到问题时请按照以下问题检查列表检查
//// 问题1：PWM_CHx 对应的通道长时间无信号、电压变化
////      查看程序是否正常烧录，是否下载报错，确认正常按下复位按键
////      查看端口是否被外部拉低或者拉高，使用万用表的蜂鸣器档测量是否与GND或者VCC短接

/*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          cpu0_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.8.0
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
********************************************************************************************************************/
#include "zf_common_headfile.h"
#include "pi_uart.h"
#pragma section all "cpu0_dsram"
// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU0的RAM中

// *************************** 例程硬件连接说明 ***************************
// 核心板正常供电即可 无需额外连接


// *************************** 例程测试说明 ***************************
// 1.核心板烧录完成本例程，完成上电
// 2.使用万用表检测 PWM_CHx 对应的通道，会看到电压变化
// 2.使用示波器检测 PWM_CHx 对应的通道，会看到脉宽变化
// 如果发现现象与说明严重不符 请参照本文件最下方 例程常见问题说明 进行排查

// **************************** 代码区域 ****************************
#define CHANNEL_NUMBER          (4)
#define PIT0                            (CCU60_CH0 )
#define PWM_CH1                 (ATOM1_CH5_P20_9)
#define PWM_CH2                 (ATOM0_CH7_P20_8)
#define PWM_CH3                 (ATOM0_CH3_P21_5)
#define PWM_CH4                 (ATOM0_CH2_P21_4)
#define PWM_CH5                 (ATOM0_CH1_P33_9)
  speedcontroller speed;
int16 duty = 0;
int16 duty_temp = 0;
uint8 channel_index = 0;
pwm_channel_enum channel_list[CHANNEL_NUMBER] = {PWM_CH1, PWM_CH2, PWM_CH3, PWM_CH5};

//IFX_INTERRUPT(uart1_rx_isr, 0, 30)
//{
//    gpio_toggle_level(P15_1);  // 进入中断就翻转
//    interrupt_global_enable(0);                     // 开启中断嵌套
//   // camera_uart_handler();                          // 摄像头参数配置统一回调函数
//        uint8 data = uart_read_byte(UART_1);
// //       printf("%d",data);
//        uart1_recv_callback(&data, 1);
//        gpio_toggle_level (P15_1);
//    gpio_toggle_level(P20_9);
//
//    uart_flag_clear(ERU_CH3_REQ6_P02_0);
//
//
//}
    PIDController pid = {-20.0f, -0.5f, 0.0f};  // Kp=0.8, Ki=0.1, Kd=0.05
    speedcontroller speed;

int core0_main(void)
{
    clock_init();                   // 获取时钟频率<务必保留>
    debug_init();                   // 初始化默认调试串口
    DRV8701_init();
    coder_Init();
    servo_Init();
    gpio_init(P20_9, GPO, GPIO_HIGH, GPO_PUSH_PULL);
//    uart_rx_interrupt(UART_1,1);
    uint8 buffer[4];
    uint8 index = 0;
    uint8 data;

    uart1_init(115200);
    printf("UART1 initialized!\r\n");
    pit_ms_init(PIT0, 10);
    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();         // 等待所有核心初始化完毕
    rc_data_t rc;

    volatile uint8 test_rx_flag = 0;
    volatile uint8 test_rx_data = 0;
    PIDController pid = {0.00f, 0.00f, 0.00f};  // Kp=0.8, Ki=0.1, Kd=0.05
//    speedcontroller speed;
    while (TRUE)
    {
//        // 此处编写需要循环执行的代码
//
//        for(duty = 0; duty <= PWM_DUTY_MAX / 2; duty ++)                        // 输出占空比递增到 50%
//        {
//          // 呼吸流水灯
//            for(channel_index = 0; channel_index < CHANNEL_NUMBER; channel_index++)
//            {
//                duty_temp = (duty + channel_index * PWM_DUTY_MAX / 8) % (PWM_DUTY_MAX / 2) + (PWM_DUTY_MAX / 2);
//                pwm_set_duty(channel_list[channel_index], duty_temp);           // 更新对应通道占空比
//            }
//            system_delay_us(200);
//        }

        // 此处编写需要循环执行的代码
       // motor_test(8000);

        //电机空转测试
        //DRV8701_ctrl(4000);

        //编码器测试
        //encoder_test();
       // system_delay_ms(500);
        //servo_test();
 //       pwm_set_duty(ATOM1_CH1_P33_9, 650);//右转
   //     system_delay_ms(3000);
      //  pwm_set_duty(ATOM1_CH1_P33_9, 700);
//        system_delay_ms(3000);
//        pwm_set_duty(ATOM1_CH1_P33_9, 1500);
//        system_delay_ms(1000);
//        pwm_set_duty(ATOM1_CH1_P33_9, 600);
//        system_delay_ms(1000);
//        pwm_set_duty(ATOM1_CH1_P33_9, 500);
//        system_delay_ms(1000);
//        pwm_set_duty(ATOM1_CH1_P33_9, 2000);
  //      system_delay_ms(500);
 //       set_servo_angle(180);
//        if(uart1_get_data(&rc))
//        {
//         // 收到数据时用 printf 输出
//            printf("Received! speed=%d, angle=%d\r\n", rc.speed, rc.angle);
//
//            DRV8701_ctrl(rc.speed);
//            pwm_set_duty(ATOM1_CH1_P33_9, rc.angle);
//         }
      //  printf("%d",rc.angle);
//        system_delay_ms(500);
 //       printf("0");
//        if(test_rx_flag)
//            {
//                test_rx_flag = 0;
//                printf("Received: 0x%02X\r\n", test_rx_data);
//            }
//            system_delay_ms(10);
//        if(uart_query_byte(UART_1, &data))
//               {
//                   buffer[index++] = data;
//
//                   if(index >= 4)
//                   {
//                       rc.speed = (buffer[0] << 8) | buffer[1];
//                       rc.angle = (buffer[2] << 8) | buffer[3];
//
//                       printf("Speed=%d, Angle=%d\r\n", rc.speed, rc.angle);
//
//                       DRV8701_ctrl(rc.speed);
//                       pwm_set_duty(ATOM1_CH1_P33_9, rc.angle);
//                       index = 0;
//                   }
//




            // 轮询处理接收数据
            uart1_poll_handler();

            // 获取并处理数据
            if(uart1_get_data(&rc))
            {
                // 可选：打印接收到的数据（调试用）
                float measured = encoder_calculate_Speed();
                //printf("Speed: %d, Angle: %d\r\n , measured_speed: %f\r\n", rc.speed, rc.angle, measured);
                uint32 real_speed = (uint32)rc.speed;
//                speed.exp_speed = -(float)real_speed*2.4;

//                DRV8701_ctrl(real_speed*44);
//
//
//

            // 10ms控制周期
            speed.exp_speed =(uint32)(rc.speed);
//            real_speed;
            //DRV8701_ctrl(3000);
//            int16 count = encoder_get_count(TIM4_ENCODER);
//            printf("%d", count);
//            system_delay_ms(10);
        }

    }
}







#pragma section all restore
// **************************** 代码区域 ****************************

// *************************** 例程常见问题说明 ***************************
// 遇到问题时请按照以下问题检查列表检查
// 问题1：PWM_CHx 对应的通道长时间无信号、电压变化
//      查看程序是否正常烧录，是否下载报错，确认正常按下复位按键
//      查看端口是否被外部拉低或者拉高，使用万用表的蜂鸣器档测量是否与GND或者VCC短接
