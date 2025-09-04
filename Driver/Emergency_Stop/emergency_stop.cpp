#include "emergency_stop.h"

Emergency_Stop::Emergency_Stop()
{

}
void Emergency_Stop::init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(STARBOT_EMERGENCY_STOP_CLK, ENABLE);												//使能GPIOF时钟																																		//GPIO初始化设置
	GPIO_InitStructure.GPIO_Pin = STARBOT_EMERGENCY_STOP_PIN;	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;																			//普通输入模式
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;																//100MHz
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;																			//上拉
	GPIO_Init(STARBOT_EMERGENCY_STOP_PORT, &GPIO_InitStructure);											//初始化GPIO
	GPIO_ResetBits(STARBOT_EMERGENCY_STOP_PORT,STARBOT_EMERGENCY_STOP_PIN);
}
int Emergency_Stop::Get_Base_State(void)
{
	return GPIO_ReadInputDataBit(STARBOT_EMERGENCY_STOP_PORT,STARBOT_EMERGENCY_STOP_PIN);
}