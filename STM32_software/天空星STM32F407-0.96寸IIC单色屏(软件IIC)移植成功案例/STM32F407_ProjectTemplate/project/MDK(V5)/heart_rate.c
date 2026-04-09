#include "heart_rate.h"

unsigned char Pulse = 0;     // 脉冲波高时为真，低时为假
int rate[10];                    // 数组，用于保存最后十个心跳间隔（IBI）值
unsigned long sampleCounter = 0;          // 用于确定脉冲定时
unsigned long lastBeatTime = 0;           // 用于查找心跳间隔（IBI）
int Num;                         // 声明一个整数变量Num
unsigned char firstBeat = 1;        // 用于初始化速率数组，以便在启动时获得合理的BPM
unsigned char secondBeat = 0;      // 用于初始化速率数组，以便在启动时获得合理的BPM
u32 runningTotal;

EGC_param EGC_signal;

/*
 * 离散时间 IIR 陷波滤波器
 * ----------------
 * 滤波器结构  : 直接 II 型
 * 分子 长度  : 3
 * 分母 长度  : 3
 * 稳定     : 是
 * 线性相位   : 否
 */
const int IIR_xian_NL = 3;
const float IIR_xian_num[3] = {
     0.9492331147,   -1.535891414,   0.9492331147
};
const int IIR_xian_DL = 3;
const float IIR_xian_den[3] = {
                1,   -1.535891414,   0.8984662294
};

float IIR_filter_xian(float ADC_value)
{
	float w0[3];
	float y0;
	w0[0] = IIR_xian_num[0]*(float)ADC_value - IIR_xian_num[1]*w0[1] - IIR_xian_num[2]*w0[2];
	y0 = IIR_xian_den[0]*w0[0] + IIR_xian_den[1]*w0[1] + IIR_xian_den[2]*w0[2];
	w0[2] = w0[1];
	w0[1] = w0[0];
	return y0;
}

/*
 * 离散时间 IIR 低通滤波器(实数)
 * ----------------
 * 滤波器结构  : 直接 II 型，二阶节
 * 节数     : 1
 * 稳定     : 是
 * 线性相位   : 否
 */
const float IIR_low_num[3] = 
  {
    1,		2,			1
  };
const float IIR_low_den[3] = 
  {
    1,			-0.67103,					 0.25232
	};
const float IIR_low_gain = 0.145324;
	
float IIR_filter_low(float ADC_value)
{
	float w0[3];
	float y0;
	w0[0] = IIR_low_gain * (IIR_low_num[0]*(float)ADC_value + IIR_low_num[1]*w0[1] + IIR_low_num[2]*w0[2]);
	y0 = IIR_low_den[0]*w0[0] + IIR_low_den[1]*w0[1] + IIR_low_den[2]*w0[2];
	w0[2] = w0[1];
	w0[1] = w0[0];
	return y0;
}

/*
 * 离散时间 IIR 高通滤波器(实数)
 * ----------------
 * 滤波器结构  : 直接 II 型，二阶节
 * 节数     : 1
 * 稳定     : 是
 * 线性相位   : 否
 */
const float IIR_high_num[3] = 
  {
    1,		-2,			1
  };
const float IIR_high_den[3] = 
  {
    1,			-1.9911429,					0.9911535958	
	};
const float IIR_high_gain = 0.995567;
	
float IIR_filter_high(float ADC_value)
{
	float w0[3];
	float y0;
	w0[0] = IIR_high_gain * (IIR_high_num[0]*(float)ADC_value - IIR_high_num[1]*w0[1] - IIR_high_num[2]*w0[2]);
	y0 = IIR_high_den[0]*w0[0] + IIR_high_den[1]*w0[1] + IIR_high_den[2]*w0[2];
	w0[2] = w0[1];
	w0[1] = w0[0];
	return y0;
}


/*
 * 心率采集引脚初始化
 * 参数初始化
 * ----------------
 */
void Heart_GPIO_Init(EGC_param * EGC_signal)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;//模拟输入
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	EGC_signal->IBI = 600;		EGC_signal->P = 512;     EGC_signal->T = 512;     EGC_signal->thresh = 512;		EGC_signal->amp = 100;   	EGC_signal->QS = 0;//参数初始化
}

// 计算窗口统计量(均值/标准差)
void compute_window_stats(EGC_param* ecg) {
    long sum = 0, sum_sq = 0;
    for(int i=0; i<BUFFER_SIZE; i++) {
        sum += ecg->buffer[i];
        sum_sq += (long)ecg->buffer[i] * ecg->buffer[i];
    }
    ecg->window_mean = (float)sum / BUFFER_SIZE;
    float variance = (sum_sq - (sum*sum)/(float)BUFFER_SIZE) / (BUFFER_SIZE-1);
    ecg->window_std = sqrtf(variance);
}

/*
 * 心率计算
 * ----------------
 */
void Heart_deal(EGC_param * EGC_signal)
{
	EGC_signal->Signal = ADC_Proc_Value(0); // 读取脉搏传感器的信号
	
	 // 2. 更新滑动窗口
    EGC_signal->buffer[EGC_signal->buf_idx] = EGC_signal->Signal;
    EGC_signal->buf_idx = (EGC_signal->buf_idx + 1) % BUFFER_SIZE;

    // 3. 动态统计更新(降低计算负载)
    static uint8_t stat_cnt = 0;
    if(++stat_cnt >= STAT_UPDATE_INT) {
        stat_cnt = 0;
        compute_window_stats(EGC_signal);
    }
		
		// 4. 双阈值检测
    int dyn_low = (int)(EGC_signal->window_mean - 3*EGC_signal->window_std);
    int dyn_high = (int)(EGC_signal->window_mean + 3*EGC_signal->window_std);
		
		int valid_peak = (EGC_signal->Signal > dyn_low) && 
                    (EGC_signal->Signal < dyn_high);
		
	sampleCounter += 2; // 使用这个变量跟踪时间（毫秒）
	Num = sampleCounter - lastBeatTime; // 监测自上一个心跳以来的时间，以避免噪声
		
			//  find the peak and trough of the pulse wave
	if(EGC_signal->Signal < EGC_signal->thresh && Num > (EGC_signal->IBI/5)*3 && valid_peak)
	{       // avoid dichrotic noise by waiting 3/5 of last IBI
		if (EGC_signal->Signal < EGC_signal->T)
		{                        // T is the trough
			EGC_signal->T = EGC_signal->Signal;                         // keep track of lowest point in pulse wave 
		}
	}
	if(EGC_signal->Signal > EGC_signal->thresh && EGC_signal->Signal > EGC_signal->P)
	{          // thresh condition helps avoid noise
		EGC_signal->P = EGC_signal->Signal;                             // P is the peak
	}       	// keep track of highest point in pulse wave
	
	if (Num > 250)
	{                                   // avoid high frequency noise
		if ( (EGC_signal->Signal > EGC_signal->thresh) && (Pulse == 0) && (Num > (EGC_signal->IBI/5)*3) )
		{        
			Pulse = 1;                               // set the Pulse flag when we think there is a pulse
			EGC_signal->IBI = sampleCounter - lastBeatTime;         // measure time between beats in mS
			lastBeatTime = sampleCounter;               // keep track of time for next pulse

			if(secondBeat)
			{                        // if this is the second beat, if secondBeat == TRUE
				secondBeat = 0;                  // clear secondBeat flag
				for(int i=0; i<=9; i++)
				{             // seed the running total to get a realisitic BPM at startup
					rate[i] = EGC_signal->IBI;                      
				}
			}

			if(firstBeat)
			{                         // if it's the first time we found a beat, if firstBeat == TRUE
				firstBeat = 0;                   // clear firstBeat flag
				secondBeat = 1;                   // set the second beat flag
 //       sei();                               // enable interrupts again
				return;                              // IBI value is unreliable so discard it
			} 
				// keep a running total of the last 10 IBI values
			runningTotal = 0;                  // clear the runningTotal variable    

			for(int i=0; i<=8; i++)
			{                // shift data in the rate array
				rate[i] = rate[i+1];                  // and drop the oldest IBI value 
				runningTotal += rate[i];              // add up the 9 oldest IBI values
			}

			rate[9] = EGC_signal->IBI;                          // add the latest IBI to the rate array
			runningTotal += rate[9];                // add the latest IBI to runningTotal
			runningTotal /= 10;                     // average the last 10 IBI values 
			EGC_signal->BPM = 60000/runningTotal;               // how many beats can fit into a minute? that's BPM!
			if(EGC_signal->BPM <= 40 || EGC_signal->BPM >= 115)
			{
				EGC_signal->QS = 0;
			}
			else
			{
					EGC_signal->QS = 1;
			}// set Quantified Self flag 
				// QS FLAG IS NOT CLEARED INSIDE THIS ISR
		}                       
	}
	if (EGC_signal->Signal < EGC_signal->thresh && Pulse == 1)
	{   // when the values are going down, the beat is over
		Pulse = 0;                         // reset the Pulse flag so we can do it again
		EGC_signal->amp = EGC_signal->P - EGC_signal->T;                           // get amplitude of the pulse wave
		EGC_signal->thresh = EGC_signal->amp/2 + EGC_signal->T;                    // set thresh at 50% of the amplitude
		EGC_signal->P = EGC_signal->thresh;                            // reset these for next time
		EGC_signal->T = EGC_signal->thresh;
	}
	if (Num > 2500)
	{                           // if 2.5 seconds go by without a beat
		EGC_signal->thresh = 512;                          // set thresh default
		EGC_signal->P = 512;                               // set P default
		EGC_signal->T = 512;                               // set T default
		lastBeatTime = sampleCounter;          // bring the lastBeatTime up to date        
		firstBeat = 1;                      // set these to avoid noise
		secondBeat = 0;                    // when we get the heartbeat back
		EGC_signal->QS = 0;
	}
}

