#include "ui.h"

uint8_t ui_state;
screen_motion ui_motion;
uint8_t Is_first = 1;
int n;
uint8_t send_flag = 0;
int32_t i = 0;

void Screen_on(void)
{
	OLED_ShowPicture(38, 12, 52, 52, Coros, 1);
	OLED_Refresh(0, 128);  
	delay_ms(100);
	OLED_Clear();
}

void UI_show(void)
{
//	ui_motion = key_scan();
//	switch(ui_motion)
//	{
//		case NEXT:
//			ui_state++;
//			if(ui_state > 1)
//				ui_state = 0;
//			OLED_Clear();
//			Is_first = 1;
//			break;
//		case LAST:
//			ui_state--;
//			if(ui_state < 0)
//				ui_state = 1;
//			OLED_Clear();
//			Is_first = 1;
//			break;
//		default:
//			break;
//	}
	
	if(ui_state == 0)
	{
				if(Is_first == 1)
				{
							OLED_ShowPicture(46, 16, 36, 36, Heart_pic, 1);
							OLED_Refresh(0, 128);
							Is_first = 0;
				}
				OLED_ShowString(100,1,"BPM",12, 0);
				OLED_ShowNum(110, 16, EGC_signal.Signal, 3, 12, 1);
				OLED_Refresh(100, 128);
				send_flag = 0;
	}
	else if(ui_state == 1)
	{
				if(Is_first == 1)
				{
							OLED_ShowPicture(46, 14, 46, 46, Snore, 1);
							OLED_Refresh(0, 128);
							Is_first = 0;
				}
				OLED_ShowString(97,1,"Sound",12, 0);
				OLED_ShowNum(110, 16, Sound, 3, 12, 1);
				OLED_Refresh(97, 128);

	}	
}

