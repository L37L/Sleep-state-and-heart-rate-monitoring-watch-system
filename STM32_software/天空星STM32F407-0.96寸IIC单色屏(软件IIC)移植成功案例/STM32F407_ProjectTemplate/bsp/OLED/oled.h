#ifndef __OLED_H
#define __OLED_H 

#include "stm32f4xx.h"
#include "stdlib.h"	

#ifndef u8
#define u8 uint8_t
#endif

#ifndef u16
#define u16 uint16_t
#endif

#ifndef u32
#define u32 uint32_t
#endif

//-----------------OLED端口定义---------------- 

#define OLED_SCL_Clr() GPIO_ResetBits(GPIOB,GPIO_Pin_6)//SCL
#define OLED_SCL_Set() GPIO_SetBits(GPIOB,GPIO_Pin_6)

#define OLED_SDA_Clr() GPIO_ResetBits(GPIOB,GPIO_Pin_7)//DIN
#define OLED_SDA_Set() GPIO_SetBits(GPIOB,GPIO_Pin_7)

//#define OLED_RES_Clr() GPIO_ResetBits(GPIOD,GPIO_Pin_4)//RES
//#define OLED_RES_Set() GPIO_SetBits(GPIOD,GPIO_Pin_4)


#define OLED_CMD  0	//写命令
#define OLED_DATA 1	//写数据

void OLED_ClearPoint(u8 x,u8 y);
void OLED_ColorTurn(u8 i);
void OLED_DisplayTurn(u8 i);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_WaitAck(void);
void Send_Byte(u8 dat);
void OLED_WR_Byte(u8 dat,u8 mode);
void OLED_DisPlay_On(void);
void OLED_DisPlay_Off(void);
void OLED_Refresh(u8 row1, u8 row2);
void OLED_Clear(void);
void OLED_DrawPoint(u8 x,u8 y,u8 t);
void OLED_DrawLine(u8 x1,u8 y1,u8 x2,u8 y2,u8 mode);
void OLED_DrawCircle(u8 x,u8 y,u8 r);
void OLED_ShowChar(u8 x,u8 y,u8 chr,u8 size1,u8 mode);
void OLED_ShowChar6x8(u8 x,u8 y,u8 chr,u8 mode);
void OLED_ShowString(u8 x,u8 y,u8 *chr,u8 size1,u8 mode);
void OLED_ShowNum(u8 x,u8 y,u32 num,u8 len,u8 size1,u8 mode);
void OLED_ShowChinese(u8 x,u8 y,u8 num,u8 size1,u8 mode);
void OLED_ScrollDisplay(u8 num,u8 space,u8 mode);
void OLED_ShowPicture(u8 x,u8 y,u8 sizex,u8 sizey,u8 BMP[],u8 mode);
void OLED_Init(void);


//#include "board.h"
//extern u8 Is_Init; // 高四位 是 是否进入刷新
//extern u8 OLED_Frame_Buffer[8][128];

//void OLED_WR_CMD(u8 CMD);
//void OLED_WR_Dat(u8 CMD);
//void OLED_Set_Y(u8 y); // 行刷新控制
//void OLED_Refresh(void);
//void OLED_ShowChar(u8 x,u8 y,u8 chr,u8 SIZE,u8 Is_Reverse);
//void OLED_ShowString(u8 x,u8 y,u8* str,u8 SIZE);
//void OLED_Show_Num(u8 x, u8 y,int Num,u8 len,u8 SIZE);
//void OLED_Show_Num_Reverse(u8 x, u8 y,int Num,u8 len,u8 SIZE);
//void OLED_Clear(void);
//void OLED_Draw_Dot(u8 x,u8 y);
//void OLED_Draw_Line(u8 x1,u8 y1,u8 x2,u8 y2);
//void OLED_Draw_Circle(u16 x0,u16 y0,u8 r);
//void OLED_Draw_Rectangle(u16 x1, u16 y1, u16 x2, u16 y2);

//void OLED_Init(void);
//void OLED_DrawWave(uint8_t x,u8 y);
//void OLED_ClearArea(uint8_t X, uint8_t Y, uint8_t Width, uint8_t Height);
#endif

