
#include "led.h"
GPIO_TypeDef*   LED_PORT[ENCODERn] = {STARBOT_LED_R_GPIO_PORT, STARBOT_LED_G_GPIO_PORT, STARBOT_LED_B_GPIO_PORT};
const uint32_t  LED_PORT_CLK[ENCODERn] = {STARBOT_LED_R_GPIO_CLK, STARBOT_LED_G_GPIO_CLK, STARBOT_LED_B_GPIO_CLK};
const uint16_t  LED_PIN[LEDRn] = {STARBOT_LED_R_PIN, STARBOT_LED_G_PIN, STARBOT_LED_B_PIN};
void LED::init()
{
		GPIO_InitTypeDef  GPIO_InitStructure;
		RCC_AHB1PeriphClockCmd(STARBOT_LED_R_GPIO_CLK|STARBOT_LED_G_GPIO_CLK|STARBOT_LED_B_GPIO_CLK, ENABLE);			//使能GPIOF时钟																																										//GPIO初始化设置
		GPIO_InitStructure.GPIO_Pin = STARBOT_LED_R_PIN|STARBOT_LED_G_PIN|STARBOT_LED_B_PIN;	
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;																	//普通输出模式
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;																	//推挽输出
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;																//100MHz
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;																	//上拉
		GPIO_Init(STARBOT_LED_R_GPIO_PORT, &GPIO_InitStructure);														//初始化GPIO
		GPIO_SetBits(STARBOT_LED_R_GPIO_PORT,STARBOT_LED_R_PIN);
		GPIO_Init(STARBOT_LED_G_GPIO_PORT, &GPIO_InitStructure);														//初始化GPIO
		GPIO_SetBits(STARBOT_LED_G_GPIO_PORT,STARBOT_LED_R_PIN);
		GPIO_Init(STARBOT_LED_B_GPIO_PORT, &GPIO_InitStructure);														//初始化GPIO
		GPIO_SetBits(STARBOT_LED_B_GPIO_PORT,STARBOT_LED_R_PIN);	
}
void LED::on_off(LED_TypeDef Type,bool status)                                         									//led亮灭选择函数
{																										                  
		if(status == true)
		{ 
			GPIO_ResetBits(LED_PORT[Type], LED_PIN[Type]);                        										//低电平亮
			
		}
		else
		{
			GPIO_SetBits(LED_PORT[Type], LED_PIN[Type]);                          										//高电平灭
		}

}
void LED::Flashing(LED_TypeDef Type,int bunmber)
{  
	 int i = 0;
	 for(i = 0;i<bunmber;i++)
	 {
			GPIO_ResetBits(LED_PORT[Type], LED_PIN[Type]);
			delay(100);
			GPIO_SetBits(LED_PORT[Type], LED_PIN[Type]);
			delay(100); 	
   }
}