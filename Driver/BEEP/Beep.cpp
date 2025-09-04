#include"Beep.h"
BEEP::BEEP()
{

}
void BEEP::init()
{
		GPIO_InitTypeDef  GPIO_InitStructure;
		RCC_AHB1PeriphClockCmd(STARBOT_Beep_GPIO_CLK, ENABLE);		//使能GPIOF时钟
		//GPIO初始化设置
		GPIO_InitStructure.GPIO_Pin = STARBOT_Beep_PIN;	
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;						//普通输出模式
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;					//推挽输出
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;			//100MHz
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;						//上拉
		GPIO_Init(STARBOT_Beep_GPIO_PORT, &GPIO_InitStructure);									//初始化GPIO
		GPIO_SetBits(STARBOT_Beep_GPIO_PORT,STARBOT_Beep_PIN);						//GPIO设置高，灯灭
}
void BEEP::on_off(bool status)
{
	if(status == true)
		{
			GPIO_SetBits(STARBOT_Beep_GPIO_PORT, STARBOT_Beep_PIN);
		}
		else
		{
			GPIO_ResetBits(STARBOT_Beep_GPIO_PORT, STARBOT_Beep_PIN);
		}
}
void BEEP::flashing(int Delay_s,int bunmber)
{ 
	 int i;
	 for(i = 0;i<bunmber;i++)
	 {
		 GPIO_SetBits(STARBOT_Beep_GPIO_PORT, STARBOT_Beep_PIN);
     delay(Delay_s);
		 GPIO_ResetBits(STARBOT_Beep_GPIO_PORT, STARBOT_Beep_PIN);
     delay(Delay_s); 	
   }

}