#ifdef __cplusplus
extern "C" {
#endif
	#include "Button.h"
	void ButtonInit(void)
	{
		GPIO_InitTypeDef  GPIO_InitStructure;

		RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC|RCC_AHB1Periph_GPIOE, ENABLE);

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_5;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
		GPIO_Init(GPIOC, &GPIO_InitStructure);

		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7;//WK_UP对应引脚PA0
		GPIO_Init(GPIOE, &GPIO_InitStructure);//初始化GPIOA0
		GPIO_SetBits(GPIOC, GPIO_Pin_4|GPIO_Pin_5);
		GPIO_SetBits(GPIOE, GPIO_Pin_7);
	}
	//按键处理函数
	//返回按键值
	//mode:0,不支持连续按;1,支持连续按;
	//0，没有任何按键按下
	//1，KEY0按下
	//2，KEY1按下
	//3，KEY2按下 
	u8 ButtonScan(u8 mode)                                         
	{																										                  
		static u8 key_up=1;//按键按松开标志
		if(mode)key_up=1;  //支持连按		  
		if(key_up&&(KEY0==0||KEY1==0||KEY2==0))
		{
			delay(10);//去抖动 
			key_up=0;
			if(KEY0==0)return 1;
			else if(KEY1==0)return 2;
			else if(KEY2==0)return 3;
		}
		else if(KEY0==1&&KEY1==1&&KEY2==1)
			key_up=1; 	    
		return 0;// 无按键按下
	}
#ifdef __cplusplus
}
#endif






