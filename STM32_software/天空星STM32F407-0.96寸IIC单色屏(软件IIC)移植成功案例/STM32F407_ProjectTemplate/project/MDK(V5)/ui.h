#ifndef __UI_H
#define __UI_H 

#include "board.h"
#include "stm32f4xx.h"
#include <stdio.h>
#include "oled.h"
#include "fount.h"
#include "heart_rate.h"
#include "adc_dma.h"
#include "key.h"
#include "timer.h"
#include "bsp_uart.h"


typedef enum
{
	NONE,
	NEXT,
	LAST,
	SHUT
}screen_motion;

void Screen_on(void);
void UI_show(void);
#endif
