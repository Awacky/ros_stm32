#ifdef __cplusplus
extern "C" {
#endif
#ifndef __PSTWO_H
#define __PSTWO_H

#include "pconfig.h"
	
//平的为底面，灯面对自己左到右是9-1
//接收器管脚      板子               接板子丝印
//CLK 7          PE15    SPI-SCL     CLK
//CS  6          PB10     CS         CS
//VDD 5                              VCC（不能5V供电！！）
//GND 4                              GND
//DO  2          PB11    SPI-MOSI    DI 
//DI  1          PE10    SPI-MISO    D0

#define DI   PEin(10)           //PE10  输入

#define DO_H PBout(11)=1        //命令位高
#define DO_L PBout(11)=0        //命令位低

#define CS_H PBout(10)=1       //CS拉高
#define CS_L PBout(10)=0       //CS拉低

#define CLK_H PEout(15)=1      //时钟拉高
#define CLK_L PEout(15)=0      //时钟拉低


//These are our button constants
#define PSB_SELECT      1
#define PSB_L3          2
#define PSB_R3          3
#define PSB_START       4
#define PSB_PAD_UP      5
#define PSB_PAD_RIGHT   6
#define PSB_PAD_DOWN    7
#define PSB_PAD_LEFT    8
#define PSB_L2          9
#define PSB_R2          10
#define PSB_L1          11
#define PSB_R1          12
#define PSB_GREEN       13
#define PSB_RED         14
#define PSB_BLUE        15
#define PSB_PINK        16

#define PSB_TRIANGLE    13
#define PSB_CIRCLE      14
#define PSB_CROSS       15
#define PSB_SQUARE      16

//#define WHAMMY_BAR		8

//These are stick values
#define PSS_RX 5                //右摇杆X轴数据
#define PSS_RY 6
#define PSS_LX 7
#define PSS_LY 8


typedef struct __PSTwo_Data_
{
	int PS2_LX;
	int PS2_LY;
	int PS2_RX;
	int PS2_RY;
	int PS2_KEY;
}PSTwo_Data;

void PS2_Init(void);
u8 PS2_RedLight(void);                   //判断是否为红灯模式
void PS2_ReadData(void);                 //读手柄数据
void PS2_Cmd(u8 CMD);		             //向手柄发送命令
u8 PS2_DataKey(void);		             //按键值读取
u8 PS2_AnologData(u8 button);            //得到一个摇杆的模拟量
void PS2_ClearData(void);	             //清除数据缓冲区
void PS2_Vibration(u8 motor1, u8 motor2);//振动设置motor1  0xFF开，其他关，motor2  0x40~0xFF
void PS2_EnterConfing(void);	         //进入配置
void PS2_TurnOnAnalogMode(void);         //发送模拟量
void PS2_VibrationMode(void);            //振动设置
void PS2_ExitConfing(void);	             //完成配置
void PS2_SetInit(void);		             //配置初始化
PSTwo_Data PS2_Receive (void);           //获取手柄按键和杆量数据
u8 PS2_check(void);                      //检查手柄是否插入
#endif

#ifdef __cplusplus
}
#endif