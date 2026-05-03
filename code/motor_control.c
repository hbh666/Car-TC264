
#include "zf_common_headfile.h"
#include "motor_control.h"
#include <math.h>
#include <stdlib.h>

int encoder_data_quaddec = 0;
int encoder_data_dir = 0;

// 定义 max_integral（积分限幅值）
#ifndef max_integral
#define max_integral    10000.0f
#endif

//PID控制器初始化
void PID_Init(PIDController *pid, float kp, float ki, float kd)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0;
    pid->derivative = 0;
    pid->last_error = 0;
    pid->error = 0;
    pid->output = 0;
}

//PID控制器更新
float PID_Update(PIDController *pid, float set_value, float measured_value)
{
    pid->last_error = pid->error;
    pid->error = set_value - measured_value;
    pid->integral += pid->error;

    // 积分限幅
    if(pid->integral >= max_integral) {
        pid->integral = max_integral;
    }
    if(pid->integral <= -max_integral) {
        pid->integral = -max_integral;
    }

    pid->derivative = (pid->error - pid->last_error);
    pid->output = pid->kp * pid->error + pid->ki * pid->integral + pid->kd * pid->derivative;

    return pid->output;
}

//DRV8701驱动初始化
void DRV8701_init(void)
{
    gpio_init(DIR, GPO, 1, GPO_PUSH_PULL);
    pwm_init(PWM, 17000, 0);
}
void DRV8701_ctrl(float speed)
{
    if(speed>=0)
    {
    gpio_set_level(DIR,0);
    pwm_set_duty(PWM, speed);
    }
    else
    {
    gpio_set_level(DIR,1);
    pwm_set_duty(PWM, -speed);
    }
}

//编码器初始化
void coder_Init(void)
{
    //encoder_quad_init(ENCODER_3, ENCODER_3_A, ENCODER_3_B);
    encoder_dir_init(ENCODER_3,ENCODER_3_B , ENCODER_3_A);
    //encoder_clear_count(ENCODER_3);
}

//获取编码器数据
float coder_Get(void)
{
    float speed = speed*0.3+encoder_get_count(ENCODER_3)*0.7;
    encoder_clear_count(ENCODER_3);
    return speed;
}

//通过编码器计算当前转速（返回 RPS）
float encoder_calculate_Speed(void)
{
    float pulse_delta = (float)encoder_get_count(ENCODER_3);

    // 速度 = 脉冲数 / (分辨率 × 采样周期)
    float speed_rps = pulse_delta / ((float)ENCODER_RESOLUTION * PIT_PERIOD_S);

    // 清零编码器计数，为下次采样做准备
    encoder_clear_count(ENCODER_3);

    return speed_rps;
}


//舵机初始化
void servo_Init(void)
{
    pwm_init(ATOM1_CH1_P33_9, 50, 750);
    system_delay_ms(500);
    printf("Servo initialized!\r\n");
}

//设置舵机角度（0-180度）
void set_servo_angle(float angle)
{
    // 限制角度范围
    if(angle < 55) angle = 55;
    if(angle > 125) angle = 125;

    // 计算 PWM 占空比（线性映射）
    // 角度 55° -> 250, 125° -> 1250
    int pwm = (int)(250.0f + (angle - 55.0f) / 70.0f * 1000.0f);

    // 最终限制
    if(pwm > STEERING_RIGHT) pwm = STEERING_RIGHT;
    if(pwm < STEERING_LEFT) pwm = STEERING_LEFT;

    pwm_set_duty(ATOM1_CH1_P33_9, (uint16)pwm);
}



//void pid_calculate_callback(int16 count ,speedcontroller *speed, PIDController *pid)
//{
//    float expect_speed = speed->exp_speed;
//    uint32 result = (uint32)PID_Update(pid, expect_speed, (float)count)*16;
//    if(count > 0){
//        gpio_set_level(DIR,1);
//        pwm_set_duty(PWM, result);
//    }
//    if(count <0){
//        gpio_set_level(DIR,0);
//        pwm_set_duty(PWM, -result);
//    }
//}

void pid_calculate_callback(int16 count, speedcontroller *speed, PIDController *pid)
{
 float expect_speed = 0;
expect_speed = speed->exp_speed;
 float current_speed = 0;
current_speed =(float)count / ((float)ENCODER_RESOLUTION * PIT_PERIOD_S);

    // PID 计算
    float output = PID_Update(pid, expect_speed, count);

    // 关键：限制输出范围
    if(output > 6000) output = 3000;
    if(output < -6000) output = -3000;

    // 直接使用 DRV8701_ctrl 函数

    DRV8701_ctrl(output);
    //printf("%f\r\n",output);
    //printf("expect: %f current_speed:%f", expect_speed , current_speed);
}
