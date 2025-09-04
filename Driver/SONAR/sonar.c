#ifdef __cplusplus
extern "C" {
#endif


#include "sonar.h"

u8  Soanr1_CAPTURE_STA = 0;	//Soanr1输入捕获状态		    				
u16	Soanr1_CAPTURE_VAL = 0;	//Soanr1输入捕获值(TIM10是16位)
u8  Soanr2_CAPTURE_STA = 0;	//Soanr2输入捕获状态		    				
u16	Soanr2_CAPTURE_VAL = 0;	//Soanr2输入捕获值(TIM11是16位)
long long Soanr1MeanVal = 0;
long long Soanr2MeanVal = 0;
/*
//超声波初始化函数
///函数名称：Sonar_Init
//输入参数：SonaerID 0：使用超声波1和2 1：使用超声波1，2：使用超声波2
///返回值：NULL
*/
void Sonar_Init(uint8_t SonarID)
{	
	switch(SonarID)
	{	
		case 0:
			Sonar_1_TRIG_Init();
			Sonar1_TIM11_Init(0XFFFF,167);
			
			Sonar_2_TRIG_Init();
			Sonar2_TIM10_Init(0XFFFF,167);	
			break;		
		case 1:
			Sonar_1_TRIG_Init();
			Sonar1_TIM11_Init(0XFFFF,167);
			break;
		case 2:
			Sonar_2_TRIG_Init();
			Sonar2_TIM10_Init(0XFFFF,167);			
			break;
	}

}
//定时器10通道1输入捕获配置
//arr：自动重装值(TIM10是16位的!!)
//psc：时钟预分频数
void Sonar2_TIM10_Init(u16 arr,u16 psc)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_ICInitTypeDef  TIM_ICInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM10,ENABLE);  
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;		//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; 		//推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN; 		//下拉
	GPIO_Init(GPIOB,&GPIO_InitStructure);

	GPIO_PinAFConfig(GPIOB,GPIO_PinSource8,GPIO_AF_TIM10);
  
	TIM_TimeBaseStructure.TIM_Prescaler=psc;  //定时器分频
	TIM_TimeBaseStructure.TIM_Period=arr;   //自动重装载值
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	TIM_TimeBaseInit(TIM10,&TIM_TimeBaseStructure);
	
	//初始化TIM10输入捕获参数
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_1; //CC1S=01 	选择输入端 IC1映射到TI1上
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;	//上升沿捕获
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; //映射到TI1上
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;	 //配置输入分频,不分频 
	TIM_ICInitStructure.TIM_ICFilter = 0x00;//IC1F=0000 配置输入滤波器 不滤波
	TIM_ICInit(TIM10, &TIM_ICInitStructure);

	TIM_ITConfig(TIM10,TIM_IT_Update|TIM_IT_CC1,ENABLE);//允许更新中断 ,允许CC1IE捕获中断	

	TIM_Cmd(TIM10,ENABLE ); 	//使能定时器5

	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_TIM10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=3;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、
}
//定时器11通道1输入捕获配置
//arr：自动重装值(TIM11是16位的!!)
//psc：时钟预分频数
void Sonar1_TIM11_Init(u16 arr,u16 psc)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_ICInitTypeDef  TIM_ICInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM11,ENABLE);  	//TIM11时钟使能    
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE); 	//使能PORTA时钟	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //GPIOA0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN; //下拉
	GPIO_Init(GPIOB,&GPIO_InitStructure); //初始化PA0

	GPIO_PinAFConfig(GPIOB,GPIO_PinSource9,GPIO_AF_TIM11); //PA0复用位定时器5
  
	TIM_TimeBaseStructure.TIM_Prescaler=psc;  //定时器分频
	TIM_TimeBaseStructure.TIM_Period=arr;   //自动重装载值
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	TIM_TimeBaseInit(TIM11,&TIM_TimeBaseStructure);
	
	//初始化TIM5输入捕获参数
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_1; //CC1S=01 	选择输入端 IC1映射到TI1上
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;	//上升沿捕获
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; //映射到TI1上
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;	 //配置输入分频,不分频 
	TIM_ICInitStructure.TIM_ICFilter = 0x00;//IC1F=0000 配置输入滤波器 不滤波
	TIM_ICInit(TIM11, &TIM_ICInitStructure);

	TIM_ITConfig(TIM11,TIM_IT_Update|TIM_IT_CC1,ENABLE);//允许更新中断 ,允许CC1IE捕获中断	

	TIM_Cmd(TIM11,ENABLE ); 	//使能定时器11

	NVIC_InitStructure.NVIC_IRQChannel = TIM1_TRG_COM_TIM11_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、
}
void Sonar_1_TRIG_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
	//GPIO初始化设置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOE, &GPIO_InitStructure);
	GPIO_ResetBits(GPIOE,GPIO_Pin_1);						
}
void Sonar_1_TRIG_Enabled(void)
{
	GPIO_SetBits(GPIOE,GPIO_Pin_1);
    delay_us(20);
    GPIO_ResetBits(GPIOE,GPIO_Pin_1);
}
void Sonar_2_TRIG_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
	//GPIO初始化设置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOE, &GPIO_InitStructure);
	GPIO_ResetBits(GPIOE,GPIO_Pin_0);						
}
void Sonar_2_TRIG_Enabled(void)
{
	GPIO_SetBits(GPIOE,GPIO_Pin_0);
    delay_us(20);
    GPIO_ResetBits(GPIOE,GPIO_Pin_0);
}
//捕获状态
//[7]:0,没有成功的捕获;1,成功捕获到一次.
//[6]:0,还没捕获到低电平;1,已经捕获到低电平了.
//[5:0]:捕获低电平后溢出的次数(对于32位定时器来说,1us计数器加1,溢出时间:4294秒)
//定时器10中断服务程序
void TIM1_UP_TIM10_IRQHandler(void)
{ 		    

 	if((Soanr2_CAPTURE_STA&0X80)==0)//还未成功捕获	
	{
		if(TIM_GetITStatus(TIM10, TIM_IT_Update) != RESET)//溢出
		{	     
			if(Soanr2_CAPTURE_STA&0X40)//已经捕获到高电平了
			{
				if((Soanr2_CAPTURE_STA&0X3F)==0X3F)//高电平太长了
				{
					Soanr2_CAPTURE_STA|=0X80;		//标记成功捕获了一次
					Soanr2_CAPTURE_VAL=0XFFFF;
				}
				else 
					Soanr2_CAPTURE_STA++;
			}	 
		}
		if(TIM_GetITStatus(TIM10, TIM_IT_CC1) != RESET)//捕获1发生捕获事件
		{	
			if(Soanr2_CAPTURE_STA&0X40)		//捕获到一个下降沿 		
			{	  			
				Soanr2_CAPTURE_STA|=0X80;		//标记成功捕获到一次高电平脉宽
				Soanr2_CAPTURE_VAL=TIM_GetCapture1(TIM10);//获取当前的捕获值.
	 			TIM_OC1PolarityConfig(TIM10,TIM_ICPolarity_Rising); //CC1P=0 设置为上升沿捕获
			}
			else  								//还未开始,第一次捕获上升沿
			{
				Soanr2_CAPTURE_STA=0;			//清空
				Soanr2_CAPTURE_VAL=0;
				Soanr2_CAPTURE_STA|=0X40;		//标记捕获到了上升沿
				TIM_Cmd(TIM10,DISABLE ); 	    //关闭定时器10
	 			TIM_SetCounter(TIM10,0);
	 			TIM_OC1PolarityConfig(TIM10,TIM_ICPolarity_Falling);		//CC1P=1 设置为下降沿捕获
				TIM_Cmd(TIM10,ENABLE ); 	//使能定时器10
			}		    
		}			     	    					   
 	}
	TIM_ClearITPendingBit(TIM10, TIM_IT_CC1|TIM_IT_Update); //清除中断标志位
}
//捕获状态
//[7]:0,没有成功的捕获;1,成功捕获到一次.
//[6]:0,还没捕获到低电平;1,已经捕获到低电平了.
//[5:0]:捕获低电平后溢出的次数(对于32位定时器来说,1us计数器加1,溢出时间:4294秒)
//定时器11中断服务程序
void TIM1_TRG_COM_TIM11_IRQHandler(void)
{ 		    

 	if((Soanr1_CAPTURE_STA&0X80)==0)//还未成功捕获	
	{
		if(TIM_GetITStatus(TIM11, TIM_IT_Update) != RESET)//溢出
		{	     
			if(Soanr1_CAPTURE_STA&0X40)//已经捕获到高电平了
			{
				if((Soanr1_CAPTURE_STA&0X3F)==0X3F)//高电平太长了
				{
					Soanr1_CAPTURE_STA|=0X80;		//标记成功捕获了一次
					Soanr1_CAPTURE_VAL=0XFFFF;
				}
				else 
					Soanr1_CAPTURE_STA++;
			}	 
		}
		if(TIM_GetITStatus(TIM11, TIM_IT_CC1) != RESET)//捕获1发生捕获事件
		{	
			if(Soanr1_CAPTURE_STA&0X40)		//捕获到一个下降沿 		
			{	  			
				Soanr1_CAPTURE_STA|=0X80;		//标记成功捕获到一次高电平脉宽
				Soanr1_CAPTURE_VAL=TIM_GetCapture1(TIM11);//获取当前的捕获值.
	 			TIM_OC1PolarityConfig(TIM11,TIM_ICPolarity_Rising); //CC1P=0 设置为上升沿捕获
			}
			else  								//还未开始,第一次捕获上升沿
			{
				Soanr1_CAPTURE_STA=0;			//清空
				Soanr1_CAPTURE_VAL=0;
				Soanr1_CAPTURE_STA|=0X40;		//标记捕获到了上升沿
				TIM_Cmd(TIM11,DISABLE ); 	    //关闭定时器5
	 			TIM_SetCounter(TIM11,0);
	 			TIM_OC1PolarityConfig(TIM11,TIM_ICPolarity_Falling);		//CC1P=1 设置为下降沿捕获
				TIM_Cmd(TIM11,ENABLE ); 	//使能定时器5
			}		    
		}			     	    					   
 	}
	TIM_ClearITPendingBit(TIM11, TIM_IT_CC1|TIM_IT_Update); //清除中断标志位
}
/*
//获取超声波数据函数
///函数名称：GetSonarValue
//输入参数：Num 取平均值次数
//输入参数：SonaerID 0：使用超声波1和2 1：使用超声波1，2：使用超声波2
///返回值：SonarDate 超声波1和2的数据
*/
SonarDate GetSonarValue(uint8_t Num,uint8_t SonarID)
{	
	SonarDate DateS;
	int i;
	long long temp1 = 0,temp2 = 0;
	Sonar_1_TRIG_Enabled();
	Sonar_2_TRIG_Enabled();
	for(i = 0;i<Num;i++)
	{	
		if(SonarID == 0)
		{
			if(Soanr1_CAPTURE_STA&0X80)        		//成功捕获到了一次高电平
			{
				temp1=Soanr1_CAPTURE_STA&0X3F; 
				temp1*=0XFFFF;		 		         	 //溢出时间总和
				temp1+=Soanr1_CAPTURE_VAL;		         //得到总的高电平时间
				Soanr1MeanVal +=temp1 ;
				temp1 = 0;
				Soanr1_CAPTURE_STA=0;			         //开启下一次捕获
				Sonar_1_TRIG_Enabled();
			}
			if(Soanr2_CAPTURE_STA&0X80)        //成功捕获到了一次高电平
			{
				temp2=Soanr2_CAPTURE_STA&0X3F; 
				temp2*=0XFFFF;		 		         	 //溢出时间总和
				temp2+=Soanr2_CAPTURE_VAL;		         //得到总的高电平时间
				Soanr2MeanVal +=temp2 ;
				temp2 = 0;
				Soanr2_CAPTURE_STA=0;			         //开启下一次捕获
				Sonar_2_TRIG_Enabled();
			}			
		}
		if(SonarID == 1)
		{
			if(Soanr1_CAPTURE_STA&0X80)        		//成功捕获到了一次高电平
			{
				temp1=Soanr1_CAPTURE_STA&0X3F; 
				temp1*=0XFFFF;		 		         	 //溢出时间总和
				temp1+=Soanr1_CAPTURE_VAL;		         //得到总的高电平时间
				Soanr1MeanVal +=temp1 ;
				Soanr1_CAPTURE_STA=0;			         //开启下一次捕获
				Sonar_1_TRIG_Enabled();
			}		
		}

		if(SonarID == 2)
		{
			if(Soanr2_CAPTURE_STA&0X80)        //成功捕获到了一次高电平
			{
				temp2=Soanr2_CAPTURE_STA&0X3F; 
				temp2*=0XFFFF;		 		         	 //溢出时间总和
				temp2+=Soanr2_CAPTURE_VAL;		         //得到总的高电平时间
				Soanr2MeanVal +=temp2 ;
				temp2 = 0;
				Soanr2_CAPTURE_STA=0;			         //开启下一次捕获
				Sonar_2_TRIG_Enabled();
			}
		}
		delay(100);
	}
	switch(SonarID)
	{	
		case 0:
				DateS.Sonar1 = ((float)((Soanr1MeanVal/Num)/58.0));
				DateS.Sonar2 = ((float)((Soanr2MeanVal/Num)/58.0));		
				break;
		case 1:
				DateS.Sonar1 = ((float)((Soanr1MeanVal/Num)/58.0));
				DateS.Sonar2 = 0.0;
			break;
		case 2:
				DateS.Sonar1 = 0.0;
				DateS.Sonar2 = ((float)((Soanr2MeanVal/Num)/58.0));			
			break;
	}
	Soanr1MeanVal = 0;
	Soanr2MeanVal = 0;
	return DateS;
}

#ifdef __cplusplus
}
#endif


