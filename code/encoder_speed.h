#ifndef ENCODER_SPEED_H
#define ENCODER_SPEED_H

#include "zf_common_headfile.h"

//=============================================================================
// 编码器硬件配置
//=============================================================================
#define ENCODER_CH                  TIM5_ENCODER           // 使用TIM5编码器接口
#define ENCODER_A_PIN               TIM5_ENCODER_CH1_P10_3 // A相引脚 P10_3
#define ENCODER_B_PIN               TIM5_ENCODER_CH2_P10_1 // B相引脚 P10_1

//=============================================================================
// 编码器参数配置
//=============================================================================
#define ENCODER_PPR                 1000                    // 编码器物理刻线数（每转脉冲数）
#define ENCODER_QUAD_MODE           1                       // 1: 四倍频模式  0: 单倍频模式

#if ENCODER_QUAD_MODE
    #define ENCODER_RESOLUTION      (ENCODER_PPR * 4)       // 四倍频后分辨率 4000
#else
    #define ENCODER_RESOLUTION      ENCODER_PPR             // 单倍频分辨率 1000
#endif

//=============================================================================
// 测速周期配置
//=============================================================================
#define SPEED_MEASURE_PERIOD_MS     10                      // 测速周期 10ms
#define SPEED_MEASURE_PERIOD_S      0.01f                   // 测速周期（秒）

//=============================================================================
// 滤波器配置
//=============================================================================
#define SPEED_FILTER_SIZE           5                       // 滑动平均滤波窗口大小

//=============================================================================
// 数据结构定义
//=============================================================================

// 编码器速度结构体
typedef struct {
    int32_t raw_pulse;              // 原始脉冲数（周期内增量）
    int32_t total_pulse;            // 总脉冲数（累计）
    float speed_rps;                // 当前速度（转/秒）
    float speed_rpm;                // 当前速度（转/分钟）
} EncoderSpeed_t;

// 滑动平均滤波器结构体
typedef struct {
    float buffer[SPEED_FILTER_SIZE];
    uint8_t index;
    uint8_t filled;
    float sum;
} MovingAverage_t;

//=============================================================================
// 全局变量声明
//=============================================================================
extern volatile EncoderSpeed_t g_encoder_speed;
extern volatile float g_filtered_speed_rps;
extern volatile float g_filtered_speed_rpm;

//=============================================================================
// 函数声明
//=============================================================================
void Encoder_Speed_Init(void);                              // 编码器测速初始化
void Encoder_Speed_Update(void);                            // 更新速度测量（在中断中调用）
int32_t Encoder_Get_Pulse(void);                            // 获取当前脉冲数（不做清零）
int32_t Encoder_Get_And_Clear(void);                        // 获取脉冲数并清零
float Encoder_Calculate_Speed(int32_t pulse_delta);        // 根据脉冲增量计算速度
void MovingAverage_Init(MovingAverage_t *filter);           // 滑动平均滤波器初始化
float MovingAverage_Update(MovingAverage_t *filter, float new_value); // 更新滤波器

#endif // ENCODER_SPEED_H



