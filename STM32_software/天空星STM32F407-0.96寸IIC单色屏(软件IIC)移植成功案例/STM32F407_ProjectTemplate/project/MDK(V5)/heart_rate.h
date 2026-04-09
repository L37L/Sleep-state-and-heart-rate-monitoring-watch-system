#ifndef __HEART_RATE_H
#define __HEART_RATE_H 

#include "board.h"
#include "stm32f4xx.h"
#include "oled.h"
#include "adc_dma.h"
#include <stdio.h>

#define adc_bit_heart  1024			//心率adc分辨率

#define BUFFER_SIZE         125     // 0.5秒滑动窗口(250*0.5=125)
#define STAT_UPDATE_INT     10      // 统计量更新间隔(样本数)
#define ABS_LOW_THRESH      200      // 0.1mV对应ADC值
#define ABS_HIGH_THRESH     900    // 3mV对应ADC值
#define TIMEOUT_MS          2500    // 超时重置阈值时间(ms)

typedef struct 
{
	uint16_t BPM;                   // 用于保存脉搏率
	uint16_t Signal;                // 保存传入的原始数据
	uint16_t IBI;             // 用于保存心跳间隔，必须初始化！ 
	uint16_t P;                      // 用于查找脉冲波中的峰值，初始化为512
	uint16_t T;                     // 用于查找脉冲波中的谷值，初始化为512
	uint16_t thresh;                // 用于查找心跳的瞬时时刻，初始化为512
	uint16_t amp;                   // 用于保存脉冲波形的幅度，初始化为100
	unsigned char QS;        // 当Arduino检测到一次心跳时变为真
	
	// 滑动窗口统计
	uint16_t buffer[BUFFER_SIZE];  // 数据缓冲区
	uint8_t buf_idx;          // 缓冲区索引
	float window_mean;        // 窗口均值
	float window_std;         // 窗口标准差
}EGC_param;

extern EGC_param EGC_signal;

void Heart_GPIO_Init(EGC_param * EGC_signal);
void Heart_deal(EGC_param * EGC_signal);
float IIR_filter_xian(float ADC_value);
float IIR_filter_high(float ADC_value);
float IIR_filter_low(float ADC_value);
#endif
