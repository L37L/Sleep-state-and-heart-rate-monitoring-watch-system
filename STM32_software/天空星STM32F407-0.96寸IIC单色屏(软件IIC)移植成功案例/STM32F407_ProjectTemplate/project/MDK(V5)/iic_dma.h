#ifndef IIC_DMA_H_
#define IIC_DMA_H_
// Jeason_B  2019.05 于 青岛大学

#include "board.h"
#include "oled.h"
/*=====================================================================================================*/
/*=====================================================================================================*/
#define I2C_TIME		((u32)655350)    // IIC超时时间定义
#define I2C1_SPEED	((u32)400000)   //  IIC 总线时钟频率  会影响到刷新速度
/*=====================================================================================================*/
/*=====================================================================================================*/

void I2C_Config(void);
u32 I2C_DMA_Read( u8* ReadBuf, u8 SlaveAddr, u8 ReadAddr, u8* NumByte );
u32 I2C_DMA_ReadReg( u8* ReadBuf, u8 SlaveAddr, u8 ReadAddr, u8 NumByte );
u32 I2C_DMA_Write( u8* WriteBuf, u8 SlaveAddr, u8 WriteAddr, u16 NumByte );
u32 I2C_DMA_WriteReg( u8* WriteBuf, u8 SlaveAddr, u8 WriteAddr, u16 NumByte );
void I2C1_Send_DMA_IRQ( void );
void I2C1_Recv_DMA_IRQ( void );
u32 I2C_TimeOut( void );
/*=====================================================================================================*/
/*=====================================================================================================*/

#endif



