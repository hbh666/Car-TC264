///*
// * motor_control.h
// *
// *  Created on: 2026年4月29日
// *      Author: Lenovo
// */
//
//#ifndef CODE_MOTOR_CONTROL_H_
//#define CODE_MOTOR_CONTROL_H_
//
//#define DIR                 P21_3
//#define PWM                 ATOM0_CH0_P21_2
//void DRV8701_init(void);                        //DRV8701驱动初始化
////void DRV8701_ctrl(float speed);                 //DRV8701有刷电机驱动速度
//
//#define max_integral 10
//
//// 定义编码器参数
//#define ENCODER_PPR          1000    // 编码器物理刻线数（每转脉冲数）
//#define ENCODER_RESOLUTION   (ENCODER_PPR * 4)  // 四倍频后分辨率 = 4000
//#define PIT_PERIOD_MS        10      // PID控制周期 10ms
//#define PIT_PERIOD_S         0.01f   // 周期（秒）
//
//#define ENCODER_3                   (TIM4_ENCODER)
//#define ENCODER_3_A                 (TIM4_ENCODER_CH1_P02_8)
//#define ENCODER_3_B                 (TIM4_ENCODER_CH2_P00_9)
//
////舵机
//#define STEERING_LEFT     250    // 舵机0° (0.1ms)
//#define STEERING_CENTER   750    // 舵机90° (1.5ms)
//#define STEERING_RIGHT    1250    // 舵机180° (2.5ms)
//
//
//typedef struct{
//        float kp;
//        float ki;
//        float kd;
//        float integral;
//        float derivative;
//        float error;
//        float last_error;
//        float output;
//}PIDController;
//
////PID控制函数
//void PID_Init(PIDController *pid ,float kp , float ki ,float kd);
//float PID_Update(PIDController *pid , float set_value , float measured_value );
////8701控制函数
//void DRV8701_init(void);
////void DRV8701_ctrl(uint32 speed);
//void DRV8701_ctrl(int16 speed);
////编码器控制函数
//void coder_Init(void);
//float coder_Get(void);
//float encoder_calculate_Speed();
//void motor_test(float speed);
////舵机控制函数
//void servo_Init();
//void servo_set_angle(uint16 duty);
//void servo_set_percent(int percent);
//void servo_test(void);
//void servo_control_angle(float angle);
//
//#endif /* CODE_MOTOR_CONTROL_H_ */
#ifndef CODE_MOTOR_CONTROL_H_
#define CODE_MOTOR_CONTROL_H_

#include "zf_common_headfile.h"

// 引脚定义
#define DIR                 P21_3
#define PWM                 ATOM0_CH0_P21_2

// PWM 参数
//#define PWM_DUTY_MAX        15000   // 最大占空比

// 编码器参数
#define ENCODER_PPR         1000    // 编码器物理刻线数
#define ENCODER_RESOLUTION  (ENCODER_PPR * 4)  // 四倍频后 = 4000
#define PIT_PERIOD_MS       10      // 采样周期 10ms
#define PIT_PERIOD_S        0.01f   // 周期（秒）

#define ENCODER_3           (TIM4_ENCODER)
#define ENCODER_3_A         (TIM4_ENCODER_CH1_P02_8)
#define ENCODER_3_B         (TIM4_ENCODER_CH2_P00_9)

// 舵机参数
#define STEERING_LEFT       250
#define STEERING_CENTER     750
#define STEERING_RIGHT      1250

// PID 结构体
typedef struct {
    float kp;
    float ki;
    float kd;
    float integral;
    float derivative;
    float error;
    float last_error;
    float output;
} PIDController;

typedef struct{
        uint32 exp_speed;
        uint32 rel_speed;
}speedcontroller;



// 函数声明
void PID_Init(PIDController *pid, float kp, float ki, float kd);
float PID_Update(PIDController *pid, float set_value, float measured_value);
void pid_calculate_callback(int16 count ,speedcontroller *speed, PIDController *pid);

void DRV8701_init(void);
void DRV8701_ctrl(float speed);

void coder_Init(void);
float coder_Get(void);
float encoder_calculate_Speed(void);
//float encoder_get_speed_rpm(void);
//void motor_test(float speed);
//void encoder_test(void);

void servo_Init(void);
void set_servo_angle(float angle);

#endif


