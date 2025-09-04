#include "motor.h"

GPIO_TypeDef* MOTOR_A_PORT[MOTORn] = {STARBOT_MOTOR1_A_GPIO_PORT, STARBOT_MOTOR2_A_GPIO_PORT, 
										STARBOT_MOTOR3_A_GPIO_PORT,STARBOT_MOTOR4_A_GPIO_PORT};
GPIO_TypeDef* MOTOR_B_PORT[MOTORn] = {STARBOT_MOTOR1_B_GPIO_PORT, STARBOT_MOTOR2_B_GPIO_PORT, 
										STARBOT_MOTOR3_B_GPIO_PORT,STARBOT_MOTOR4_B_GPIO_PORT};
TIM_TypeDef * MOTOR_TIM[MOTORn] = {STARBOT_MOTOR1_TIM, STARBOT_MOTOR2_TIM, \
										STARBOT_MOTOR3_TIM, STARBOT_MOTOR4_TIM};

const uint32_t  MOTOR_TIM_CLK[MOTORn] = {STARBOT_MOTOR1_TIM_CLK, STARBOT_MOTOR2_TIM_CLK, \
											STARBOT_MOTOR3_TIM_CLK, STARBOT_MOTOR4_TIM_CLK};  
const uint16_t  MOTOR_A_CHANNEL[MOTORn] = {STARBOT_MOTOR1_A_CHANNEL, STARBOT_MOTOR2_A_CHANNEL, \
											STARBOT_MOTOR3_A_CHANNEL, STARBOT_MOTOR4_A_CHANNEL};
//const uint16_t  MOTOR_B_CHANNEL[MOTORn] = {STARBOT_MOTOR1_B_CHANNEL, STARBOT_MOTOR2_B_CHANNEL, \
//											STARBOT_MOTOR3_B_CHANNEL, STARBOT_MOTOR4_B_CHANNEL};
const uint16_t  MOTOR_A_PINSOU[MOTORn] = {STARBOT_MOTOR1_A_PINSOU,STARBOT_MOTOR2_A_PINSOU,\
											STARBOT_MOTOR3_A_PINSOU,STARBOT_MOTOR4_A_PINSOU};
const uint16_t  MOTOR_B_PINSOU[MOTORn] = {STARBOT_MOTOR1_B_PINSOU,STARBOT_MOTOR2_B_PINSOU,\
											STARBOT_MOTOR3_B_PINSOU,STARBOT_MOTOR4_B_PINSOU};
const uint32_t  MOTOR_A_PORT_CLK[MOTORn] = {STARBOT_MOTOR1_A_GPIO_CLK, STARBOT_MOTOR2_A_GPIO_CLK, \
											STARBOT_MOTOR3_A_GPIO_CLK, STARBOT_MOTOR4_A_GPIO_CLK};
const uint32_t  MOTOR_B_PORT_CLK[MOTORn] = {STARBOT_MOTOR1_B_GPIO_CLK, STARBOT_MOTOR2_B_GPIO_CLK, \
											STARBOT_MOTOR3_B_GPIO_CLK, STARBOT_MOTOR4_B_GPIO_CLK};
const uint32_t  MOTOR_AF_TIM[MOTORn] = {STARBOT_MOTOR1_AF_TIM,STARBOT_MOTOR2_AF_TIM,\
											STARBOT_MOTOR3_AF_TIM,STARBOT_MOTOR4_AF_TIM};
const uint16_t  MOTOR_A_PIN[MOTORn] = {STARBOT_MOTOR1_A_PIN, STARBOT_MOTOR2_A_PIN, \
											STARBOT_MOTOR3_A_PIN, STARBOT_MOTOR4_A_PIN,};
const uint16_t  MOTOR_B_PIN[MOTORn] = {STARBOT_MOTOR1_B_PIN, STARBOT_MOTOR2_B_PIN,\
											STARBOT_MOTOR3_B_PIN, STARBOT_MOTOR4_B_PIN};

Motor::Motor():Motor_drive_type_(1),is_direction_(1),arr_(255)
{
	
}
void Motor::update(Motor_TypeDef motor,int arr,int psc,int is_direction,int Motor_drive_type)
{	
	motor_ = motor ;
	arr_   = arr;
	psc_   = psc;
	is_direction_ = is_direction;
	Motor_drive_type_ = Motor_drive_type;
}
void Motor::init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_OCInitTypeDef       TIM_OCInitStructure;
	TIM_BDTRInitTypeDef      TIM_BDTRInitStructure;

	RCC_AHB1PeriphClockCmd(MOTOR_A_PORT_CLK[this->motor_] |MOTOR_B_PORT_CLK[this->motor_], ENABLE);
	RCC_APB2PeriphClockCmd(MOTOR_TIM_CLK[this->motor_], ENABLE);
	if(Motor_drive_type_ == 1)
	{
		/** init motor_ gpio **/
		GPIO_InitStructure.GPIO_Pin   = MOTOR_A_PIN[this->motor_];
		GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;							//复用功能
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;						//速度100MHz
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; 							//推挽复用输出
		GPIO_InitStructure.GPIO_PuPd   = GPIO_PuPd_UP;  
		GPIO_Init(MOTOR_A_PORT[this->motor_], &GPIO_InitStructure);

		GPIO_InitStructure.GPIO_Pin = MOTOR_B_PIN[this->motor_];
		GPIO_Init(MOTOR_B_PORT[this->motor_], &GPIO_InitStructure);

		GPIO_PinAFConfig(MOTOR_A_PORT[this->motor_],MOTOR_A_PINSOU[this->motor_],MOTOR_AF_TIM[this->motor_]);  //GPIOA8复用为定时器1
		GPIO_PinAFConfig(MOTOR_B_PORT[this->motor_],MOTOR_B_PINSOU[this->motor_],MOTOR_AF_TIM[this->motor_]);  //GPIOA7复用为定时器1
		
		//init timx
		//pwm value ((1 + psc)/168M)*(1+arr)
		//eg: ((1+143)/168M)*(1+9999) = 0.02s --10000 count use 0.02s
		//set arduino pwm value 490hz 255 count 
		//((1 + 575)/168M)(1 + 254) = (1 / 490)
		//TIM_DeInit(MOTOR_TIM[this->motor_]);
		TIM_TimeBaseInitStructure.TIM_Period = arr_;      //arr 自动重装载值
		TIM_TimeBaseInitStructure.TIM_Prescaler = psc_;     //psc 定时器分频
		TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;    
		TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
		TIM_TimeBaseInitStructure.TIM_RepetitionCounter  = 0;//重复计数次数然后进入中断
		TIM_TimeBaseInit(MOTOR_TIM[this->motor_], &TIM_TimeBaseInitStructure); 

		TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;                      //选择定时器模式:TIM脉冲宽度调制模式2
		TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;          //比较输出使能
		TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Disable;       //互补输出允许 TIM_OutputNState_Disable
		TIM_OCInitStructure.TIM_Pulse = 0;
		TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low;              //High为占空比高极性，此时占空比为50%，Low则为反极性，占空比为50%
		TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Set;		      //指定空闲状态下的TIM输出比较的引脚状态。		
		if(this->motor_ == MOTOR1 )
		{
			TIM_OC3Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);           
			TIM_OC3PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable);

			TIM_OC2Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);
			TIM_OC2PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable);
			TIM_SetCompare2(MOTOR_TIM[this->motor_], 0);	
			TIM_SetCompare3(MOTOR_TIM[this->motor_], 0);			
		}
		else if(this->motor_ == MOTOR2)
		{
			TIM_OC1Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);           
			TIM_OC1PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable);

			TIM_OC4Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);
			TIM_OC4PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable);
			TIM_SetCompare1(MOTOR_TIM[this->motor_], 0);	
			TIM_SetCompare4(MOTOR_TIM[this->motor_], 0);				
		}
		else if( this->motor_ == MOTOR3)
		{                      
			TIM_OC1Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);           
			TIM_OC1PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable);

			TIM_OC2Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);
			TIM_OC2PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable);
			TIM_SetCompare1(MOTOR_TIM[this->motor_], 0);	
			TIM_SetCompare2(MOTOR_TIM[this->motor_], 0);	
		}
		else if(this->motor_ == MOTOR4)
		{
			TIM_OC3Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);           
			TIM_OC3PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable); 
			
			TIM_OC4Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);           
			TIM_OC4PreloadConfig(MOTOR_TIM[this->motor_],TIM_OCPreload_Enable); 
			TIM_SetCompare3(MOTOR_TIM[this->motor_], 0);	
			TIM_SetCompare4(MOTOR_TIM[this->motor_], 0);	
		}
		TIM_BDTRInitStructure.TIM_OSSRState = TIM_OSSRState_Enable;
		TIM_BDTRInitStructure.TIM_OSSIState = TIM_OSSIState_Enable;
		TIM_BDTRInitStructure.TIM_LOCKLevel = TIM_LOCKLevel_1;
		//bit7~5 = 111,则deadtime = (32 + (bit4~bit0)* 16*1/fosc)ns = (32+31)*16*1/72000000 = 14us
		////死区时间  72:1us 172:3us 205:5us		
		TIM_BDTRInitStructure.TIM_DeadTime = 0x94;
		TIM_BDTRInitStructure.TIM_Break = TIM_Break_Disable;               
		TIM_BDTRInitStructure.TIM_BreakPolarity = TIM_BreakPolarity_Low;
		TIM_BDTRInitStructure.TIM_AutomaticOutput = TIM_AutomaticOutput_Enable;
		TIM_BDTRConfig(MOTOR_TIM[this->motor_],&TIM_BDTRInitStructure);
		
		TIM_ARRPreloadConfig(MOTOR_TIM[this->motor_],ENABLE);
		TIM_Cmd(MOTOR_TIM[this->motor_], ENABLE);
		TIM_CtrlPWMOutputs(MOTOR_TIM[this->motor_], ENABLE);
	}
	else if(Motor_drive_type_ == 2)
	{
		// init motor rotation direction gpio 
		GPIO_InitStructure.GPIO_Pin = MOTOR_B_PIN[this->motor_];	
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;							//普通输出模式
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;							//推挽输出
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;						//100MHz
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;							//上拉
		GPIO_Init(MOTOR_B_PORT[this->motor_], &GPIO_InitStructure);				//初始化GPIO
		GPIO_ResetBits(MOTOR_B_PORT[this->motor_],MOTOR_B_PIN[this->motor_]);
		//init pwm gpio 
		GPIO_InitStructure.GPIO_Pin   =  MOTOR_A_PIN[this->motor_];
		GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;							//复用功能
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;						//速度100MHz
		GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; 							//推挽复用输出
		GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
		GPIO_Init(MOTOR_A_PORT[this->motor_], &GPIO_InitStructure);
		GPIO_PinAFConfig(MOTOR_A_PORT[this->motor_],MOTOR_A_PINSOU[this->motor_],MOTOR_AF_TIM[this->motor_]);  //GPIOxx复用为定时器xx
		//init tim 
		TIM_TimeBaseInitStructure.TIM_Period = arr_; 							 //设置在下一个更新事件装入活动的自动重装载寄存器周期的值
		TIM_TimeBaseInitStructure.TIM_Prescaler =psc_; 							 //设置用来作为TIMx时钟频率除数的预分频值 
		TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1; 			 //设置时钟分割:TDTS = Tck_tim
		TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; 		 //TIM向上计数模式
		TIM_TimeBaseInit(MOTOR_TIM[this->motor_], &TIM_TimeBaseInitStructure); 	 //根据TIM_TimeBaseInitStruct中指定的参数初始化TIMx的时间基数单位

		//初始化TIM1 Channel2 PWM模式	 
		TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2; 						 //选择定时器模式:TIM脉冲宽度调制模式2
		TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; 			 //比较输出使能
		TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low; 				 //输出极性:TIM输出比较极性高
		TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
		if(this->motor_ == MOTOR1)
		{
			TIM_OC3Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);  			 //根据T指定的参数初始化外设TIMxx OC1
			TIM_OC3PreloadConfig(MOTOR_TIM[this->motor_], TIM_OCPreload_Enable);  	 //使能TIMxx在CCR2上的预装载寄存器
			TIM_SetCompare3(MOTOR_TIM[this->motor_], 0);
		}
		else if(this->motor_ == MOTOR2)
		{
			TIM_OC4Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);  			 //根据T指定的参数初始化外设TIMxx OC2
			TIM_OC4PreloadConfig(MOTOR_TIM[this->motor_], TIM_OCPreload_Enable);  	 //使能TIMxx在CCR2上的预装载寄存器
			TIM_SetCompare4(MOTOR_TIM[this->motor_], 0);
		}
		else if(this->motor_ == MOTOR3)
		{
			TIM_OC1Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);  			 //根据T指定的参数初始化外设TIMxx OC2
			TIM_OC1PreloadConfig(MOTOR_TIM[this->motor_], TIM_OCPreload_Enable);  	 //使能TIMxx在CCR2上的预装载寄存器
			TIM_SetCompare1(MOTOR_TIM[this->motor_], 0);
		}
		else if(this->motor_ == MOTOR4)
		{
			TIM_OC4Init(MOTOR_TIM[this->motor_], &TIM_OCInitStructure);  			 //根据T指定的参数初始化外设TIMxx OC2
			TIM_OC4PreloadConfig(MOTOR_TIM[this->motor_], TIM_OCPreload_Enable);  	 //使能TIMxx在CCR2上的预装载寄存器
			TIM_SetCompare4(MOTOR_TIM[this->motor_], 0);
		}	
		TIM_Cmd(MOTOR_TIM[this->motor_], ENABLE);  								 //使能TIMxx
		TIM_CtrlPWMOutputs(MOTOR_TIM[this->motor_], ENABLE);                     //使能TIM1的PWM输出，TIM1与TIM8有效,如果没有这行会问题 
	}
}

void Motor::spin(int pwm)
{   
	if(Motor_drive_type_ == 1)
	{
		if(this->motor_ == MOTOR1) 
		{   
			if(pwm > 0)
			{   
				if(is_direction_ == 1)
				{
					TIM_SetCompare3(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], abs(pwm));
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare3(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], 0);
				}
			}
			else if(pwm <0) 
			{   
				if(is_direction_ == 1)
				{
					TIM_SetCompare3(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], 0);
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare3(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], abs(pwm));
				}
			}
		}
		else if(this->motor_ ==MOTOR2)
		{
			if(pwm > 0)
			{    
				if(is_direction_ == 1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare1(MOTOR_TIM[this->motor_], abs(pwm));
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare1(MOTOR_TIM[this->motor_], 0);
				}
			}
			else if(pwm < 0) 
			{
				if(is_direction_ == 1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare1(MOTOR_TIM[this->motor_], 0);
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare1(MOTOR_TIM[this->motor_], abs(pwm));
				}
			}
		}
		else if(this->motor_ == MOTOR3)
		{   
			if(pwm > 0)
			{   
				if(is_direction_ == 1)
				{
					TIM_SetCompare1(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], abs(pwm));
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare1(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], 0);
				}
			}
			else if(pwm <0) 
			{   
				if(is_direction_ == 1)
				{
					TIM_SetCompare1(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], 0);
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare1(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare2(MOTOR_TIM[this->motor_], abs(pwm));
				}
			}
		}
		if(this->motor_ == MOTOR4)
		{
			if(pwm > 0)
			{    
				if(is_direction_ == 1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare3(MOTOR_TIM[this->motor_], abs(pwm));
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare3(MOTOR_TIM[this->motor_], 0);
				}
			}
			else if(pwm < 0) 
			{
				if(is_direction_ == 1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], abs(pwm)); 
					TIM_SetCompare3(MOTOR_TIM[this->motor_], 0);
				}
				else if(is_direction_ == -1)
				{
					TIM_SetCompare4(MOTOR_TIM[this->motor_], 0); 
					TIM_SetCompare3(MOTOR_TIM[this->motor_], abs(pwm));
				}
			}
		}
	}
	if(Motor_drive_type_ == 2)
	{
		if(pwm > 0)
		{ 
			if(is_direction_ == 1)
			{
				GPIO_SetBits(MOTOR_B_PORT[this->motor_],MOTOR_B_PIN[this->motor_]);
				
			}
			else if(is_direction_ == -1)
			{
				GPIO_ResetBits(MOTOR_B_PORT[this->motor_],MOTOR_B_PIN[this->motor_]);
			}
		}
		else if(pwm < 0)
		{
			if(is_direction_ == 1)
			{
				GPIO_ResetBits(MOTOR_B_PORT[this->motor_],MOTOR_B_PIN[this->motor_]);
			}
			else if(is_direction_ == -1)
			{
				GPIO_SetBits(MOTOR_B_PORT[this->motor_],MOTOR_B_PIN[this->motor_]);
			}
		}
		if(this->motor_ == MOTOR1)
		{
			TIM_SetCompare3(MOTOR_TIM[this->motor_], abs(pwm));
		}
		else if(this->motor_ == MOTOR3)
		{
			TIM_SetCompare1(MOTOR_TIM[this->motor_], abs(pwm));
		}
		else if(this->motor_ == MOTOR4 || this->motor_ == MOTOR2)
		{
			TIM_SetCompare4(MOTOR_TIM[this->motor_], abs(pwm));
		}
	}
	
	if(pwm == 0)
	{
		TIM_SetCompare1(MOTOR_TIM[this->motor_],0);
		TIM_SetCompare2(MOTOR_TIM[this->motor_],0);
		TIM_SetCompare3(MOTOR_TIM[this->motor_],0);
		TIM_SetCompare4(MOTOR_TIM[this->motor_],0);
	}
	
}
