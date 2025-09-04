#include "power_key.h"
const uint16_t  POWER_KEY_PIN[POWER_KEYn] ={STARBOT_POWER_KEY1_PIN, STARBOT_POWER_KEY2_PIN, STARBOT_POWER_KEY3_PIN};
void POWER_KEY::init()
{
		GPIO_InitTypeDef  GPIO_InitStructure;
		RCC_AHB1PeriphClockCmd(STARBOT_POWER_KEY_CLK, ENABLE);																	//使能GPIOF时钟
																																													//GPIO初始化设置
		GPIO_InitStructure.GPIO_Pin = STARBOT_POWER_KEY1_PIN|STARBOT_POWER_KEY2_PIN|STARBOT_POWER_KEY3_PIN;	
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;																			//普通输出模式
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;																			//推挽输出
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;																		//100MHz
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;																			//上拉
		GPIO_Init(STARBOT_POWER_KEY_PORT, &GPIO_InitStructure);																	//初始化GPIO
		GPIO_ResetBits(STARBOT_POWER_KEY_PORT,STARBOT_POWER_KEY1_PIN|STARBOT_POWER_KEY2_PIN|STARBOT_POWER_KEY3_PIN);
}
void POWER_KEY::On_Off(POWER_KEY_TypeDef Type,bool status)                                         
{																										                  
		if(status == true)
		{ 
			GPIO_ResetBits(STARBOT_POWER_KEY_PORT, POWER_KEY_PIN[Type]);                        
		}
		else
		{
			GPIO_SetBits(STARBOT_POWER_KEY_PORT, POWER_KEY_PIN[Type]);                          
		}
}