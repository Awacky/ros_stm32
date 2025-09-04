#ifdef __cplusplus
extern "C" {
#endif

#include "time6.h"
/*
 @ describetion: The timer overflow interrupt initializes the configuration
 @ param: arr:Automatic reload value
 @		  psc:Clock Prescale Number
 @ return: none
 @ author: Fu Chen Zhou
 @ date : 2020-7-17
 @ note: Tout=((arr+1)*(psc+1))/Ft us.
 @ function: void BaseBoard_TIM7_Init(u16 arr,u16 psc)
*/
_Moto_Str Motor_Rpm;	
//电机转动一圈编码器的计数值 = ppr * 减速比 * 4
static float Time_counts_per_rev = 1560;//轮子转动一圈，编码器的计数值
void BaseBoard_TIM6_Init(u16 arr,u16 psc)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	//84MHz
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6,ENABLE);  
	
	TIM_TimeBaseInitStructure.TIM_Period = arr; 	
	TIM_TimeBaseInitStructure.TIM_Prescaler=psc;  
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up; 
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	
	TIM_TimeBaseInit(TIM6,&TIM_TimeBaseInitStructure);
	
	TIM_ITConfig(TIM6,TIM_IT_Update,ENABLE); 
	TIM_Cmd(TIM6,ENABLE); 
	
	NVIC_InitStructure.NVIC_IRQChannel=TIM6_DAC_IRQn; 
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x01;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x03; 
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

/*
 @ describetion: TIM7 interrupt function
 @ param: none
 @ return: none
 @ author:  Fu Chen Zhou
 @ date : 2020-7-17
 @ note: 
 @ function void TIM7_IRQHandler(void)
*/

void SetTime_counts_per_rev(const float intput)
{
	Time_counts_per_rev = intput;
}
float GetTime_counts_per_rev(void)
{
	return Time_counts_per_rev;
}
void TIM6_DAC_IRQHandler(void)
{   
	int delta_ticks_1;
	int delta_ticks_2;
	int delta_ticks_3;
	int delta_ticks_4;
	if(TIM_GetITStatus(TIM6,TIM_IT_Update)==SET) 
	{
		////编码器采样周期 100ms	
		delta_ticks_1= (short)((TIM5 -> CNT) - 0x7fff);
		delta_ticks_2= (short)((TIM2 -> CNT) - 0x7fff);
		delta_ticks_3= (short)((TIM3 -> CNT) - 0x7fff);
		delta_ticks_4= (short)((TIM4 -> CNT) - 0x7fff);		
		Motor_Rpm.Current_Rpm1 = ((float)(delta_ticks_1 / Time_counts_per_rev)*600.f);
		Motor_Rpm.Current_Rpm2 = ((float)(delta_ticks_2 / Time_counts_per_rev)*600.f);
		Motor_Rpm.Current_Rpm3 = ((float)(delta_ticks_3 / Time_counts_per_rev)*600.f);
		Motor_Rpm.Current_Rpm4 = ((float)(delta_ticks_4 / Time_counts_per_rev)*600.f);
		Motor_Rpm.MotorEncoder1 += ((float)(delta_ticks_1 / Time_counts_per_rev));
		Motor_Rpm.MotorEncoder2 += ((float)(delta_ticks_2 / Time_counts_per_rev));
		Motor_Rpm.MotorEncoder3 += ((float)(delta_ticks_3 / Time_counts_per_rev));
		Motor_Rpm.MotorEncoder4 += ((float)(delta_ticks_4 / Time_counts_per_rev));

		TIM2->CNT = 0x7fff;
		TIM3->CNT = 0x7fff;
		TIM4->CNT = 0x7fff;
		TIM5->CNT = 0x7fff;	
	}
	TIM_ClearITPendingBit(TIM6,TIM_IT_Update);  
}

#ifdef __cplusplus
}
#endif
