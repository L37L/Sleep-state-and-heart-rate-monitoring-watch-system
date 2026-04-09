#include "adc_dma.h"

volatile unsigned short m_ADCValue[ADC_SAMPLE_PNUM][ADC_SAMPLE_CNUM];
float Sound;
float Sound_first = 0;
u8 start_flag = 1;

void RCC_Configuration(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_CRC | RCC_AHB1Periph_DMA2, ENABLE);	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_ADC1 | RCC_APB2Periph_SYSCFG ,ENABLE);                      
}

void Sound_GPIO_Config(void)
{
    // AD Sample-----------------------------------------------
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN; // 设置为模拟输入模式
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL; // 不启用上拉或下拉电阻
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

 void ADC_Config_Conver(void)
{
//	Sound_GPIO_Config();
	Heart_GPIO_Init(&EGC_signal);
	DMA_InitTypeDef    	  DMA_InitStructure;
	ADC_InitTypeDef       ADC_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;
	
	DMA_Cmd(DMA2_Stream0, DISABLE); 
	DMA_InitStructure.DMA_Channel = DMA_Channel_0;  
	DMA_InitStructure.DMA_PeripheralBaseAddr = (unsigned int)&(ADC1->DR);
	DMA_InitStructure.DMA_Memory0BaseAddr = (unsigned int)&m_ADCValue;
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
	DMA_InitStructure.DMA_BufferSize = ADC_SAMPLE_PNUM*ADC_SAMPLE_CNUM;
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
	DMA_InitStructure.DMA_Priority = DMA_Priority_High;  
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Enable;
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
	DMA_Init(DMA2_Stream0, &DMA_InitStructure);

//    //双缓冲模式设置
//    DMA_DoubleBufferModeConfig(DMA2_Stream0,(uint32_t)(u16 *)(m_ADCValue1),DMA_Memory_0);    //DMA_Memory_0首先被传输
//    DMA_DoubleBufferModeCmd(DMA2_Stream0,ENABLE);	
    		
	ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;//预分频
	ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_10Cycles;//采样间隔
	ADC_CommonInit(&ADC_CommonInitStructure);
	
	/* ADC1 Init ****************************************************************/
	ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
	ADC_InitStructure.ADC_ExternalTrigConv =  0;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_NbrOfConversion = ADC_SAMPLE_CNUM;
	ADC_Init(ADC1, &ADC_InitStructure);

	
	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);
	ADC_DMACmd(ADC1, ENABLE);
	ADC_Cmd(ADC1, ENABLE);
	DMA_Cmd(DMA2_Stream0, ENABLE);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_480Cycles);
//	ADC_RegularChannelConfig(ADC1, ADC_Channel_8, 2, ADC_SampleTime_480Cycles);

	ADC_SoftwareStartConv(ADC1);
}


uint16_t ADC_Proc_Value(unsigned char nIndex)
{
	float nValue = 0;
	uint32_t nSum = 0;
	uint8_t i = 0, j = 0;
	uint16_t Temp = 0;	
	uint16_t tempArray[ADC_SAMPLE_PNUM] = {0};
	
	for	(i=0; i<ADC_SAMPLE_PNUM; i++)					//采集10组
	{
			tempArray[i] = m_ADCValue[i][nIndex];
	}
	for(i=0; i<ADC_SAMPLE_PNUM-1; i++)						//去掉最大值'
	{
		for(j = i+1; j< ADC_SAMPLE_PNUM ;j++){
			if(tempArray[j] < tempArray[i])
			{
				Temp = tempArray[i];
				tempArray[i] = tempArray[j];
				tempArray[j] = Temp;
			}
		}
	}	
	for(i=10; i<ADC_SAMPLE_PNUM-10; i++)						//取平均值  debug
	{
		tempArray[i] = tempArray[i+1];
	}
	for(i=10; i<ADC_SAMPLE_PNUM-10; i++)						//取平均值  debug
	{
		nSum += tempArray[i] ;
	}

		nValue = (nSum / (ADC_SAMPLE_PNUM-20));
		nValue = IIR_filter_xian(nValue);
		nValue = IIR_filter_high(nValue);
//		nValue = IIR_filter_low(nValue);

//	}
	return nValue;
}

float Voltage_db(uint16_t raw)
{
	float temp;
	temp = 20 * log10((float)raw / 1024.0f * 5.0f);
	if(temp < 0 )
		temp = 0;
	return temp;
}

