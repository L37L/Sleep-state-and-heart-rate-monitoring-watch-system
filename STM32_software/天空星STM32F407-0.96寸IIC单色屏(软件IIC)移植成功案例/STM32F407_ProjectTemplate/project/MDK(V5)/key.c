#include "key.h"


void LED_init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_SetBits(GPIOB,GPIO_Pin_12);
}

void key_init(void)
{

	RCC_APB2PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;//设置为下拉输入
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 |GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_7;//启用B1,B11,B5引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}

uint8_t key_scan(void)
{
	u8 key_state = 0;
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 1)//按键按下
	{
		delay_ms(50);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 1)
		delay_ms(50);
		key_state = 1;
	}
	
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 1)//按键按下
	{
		delay_ms(50);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2) == 1)
		delay_ms(50);
		key_state = 2;
	}
	
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3) == 1)//按键按下
	{
		delay_ms(50);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_3) == 1)
		delay_ms(50);
		key_state = 3;
	}
	
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_7) == 1)//按键按下
	{
		delay_ms(50);
		while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_7) == 1)
		delay_ms(50);
		key_state = 4;
	}
	return key_state;
}

void power_pin_init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);	 
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;//	 PB12 POWER控制端口
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;//速度
 	GPIO_Init(GPIOB, &GPIO_InitStructure);
	GPIO_SetBits(GPIOB,GPIO_Pin_12);	 
}

void shut_down(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
}
