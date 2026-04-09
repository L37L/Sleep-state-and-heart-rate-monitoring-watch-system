#ifndef __TIMER_H
#define __TIMER_H 

#include "board.h"
#include "stm32f4xx.h"
#include "oled.h"
#include "adc_dma.h"
#include <stdio.h>
#include "heart_rate.h"
#include "key.h"
extern u8 x;

void Timer2_init(void);
void Timer3_init(void);

#endif
