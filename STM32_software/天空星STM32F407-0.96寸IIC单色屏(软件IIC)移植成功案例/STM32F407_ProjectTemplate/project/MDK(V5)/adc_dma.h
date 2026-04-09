#ifndef __ADC_DMA_H
#define __ADC_DMA_H 

#include "board.h"
#include "stm32f4xx.h"
#include "stdio.h"
#include "heart_rate.h"
#include "math.h"
#define ADC_SAMPLE_PNUM             100		//AD 采样点数数  10
#define ADC_SAMPLE_CNUM             1			//AD 采样通道数

extern volatile unsigned short m_ADCValue[ADC_SAMPLE_PNUM][ADC_SAMPLE_CNUM];
extern float Sound, Sound_first;
extern u8 start_flag;

void ADC_Config_Conver(void);
void RCC_Configuration(void);
void Sound_GPIO_Config(void);
uint16_t ADC_Proc_Value(unsigned char nIndex);
float Voltage_db(uint16_t raw);
#endif
