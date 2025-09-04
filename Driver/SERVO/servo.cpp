#include "servo.h"

GPIO_TypeDef* SERVO_PORT[SERVOn] = {STARBOT_SERVO1_GPIO_PORT, STARBOT_SERVO2_GPIO_PORT,STARBOT_SERVO3_GPIO_PORT,STARBOT_SERVO4_GPIO_PORT};
TIM_TypeDef*  SERVO_TIM[SERVOn] = {STARBOT_SERVO1_TIM, STARBOT_SERVO2_TIM,STARBOT_SERVO3_TIM,STARBOT_SERVO4_TIM};
const uint32_t  SERVO_PORT_CLK[SERVOn] = {STARBOT_SERVO1_GPIO_CLK, STARBOT_SERVO2_GPIO_CLK,STARBOT_SERVO3_GPIO_CLK,STARBOT_SERVO4_GPIO_CLK};
const uint16_t  SERVO_PIN[SERVOn] = {STARBOT_SERVO1_PIN, STARBOT_SERVO2_PIN,STARBOT_SERVO3_PIN,STARBOT_SERVO4_PIN};
const uint32_t  SERVO_TIM_CLK[SERVOn] = {STARBOT_SERVO1_TIM_CLK, STARBOT_SERVO2_TIM_CLK,STARBOT_SERVO3_TIM_CLK,STARBOT_SERVO4_TIM_CLK};
const uint32_t  SERVO_AF_TIM[SERVOn] = {STARBOT_SERVO1_AFTIM, STARBOT_SERVO2_AFTIM,STARBOT_SERVO3_AFTIM,STARBOT_SERVO4_AFTIM};
const uint32_t  SERVO_SOU_PIN[SERVOn] = {STARBOT_SERVO1_SOUPIN, STARBOT_SERVO2_SOUPIN,STARBOT_SERVO3_SOUPIN,STARBOT_SERVO4_SOUPIN};
Servo::Servo():
	servo_data_(0.0)
{
}
/// \ Steering gear name transfer function
/// \ return nothing
void Servo::update(Servo_TypeDef servo_)
{ 
	 servo = servo_ ; 
}
/// \ Steering gear initialization function
/// \ return nothing
void Servo::init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_BaseInitStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	RCC_AHB1PeriphClockCmd(SERVO_PORT_CLK[this->servo], ENABLE);
    if(this->servo == SERVO1 | SERVO2)
		RCC_APB2PeriphClockCmd(SERVO_TIM_CLK[this->servo], ENABLE);
	else
		RCC_APB1PeriphClockCmd(SERVO_TIM_CLK[this->servo], ENABLE);

	GPIO_InitStructure.GPIO_Pin     = SERVO_PIN[this->servo];
	GPIO_InitStructure.GPIO_Mode 	= GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed 	= GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType 	= GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd 	= GPIO_PuPd_DOWN; //下拉
	GPIO_Init(SERVO_PORT[this->servo], &GPIO_InitStructure);

	GPIO_PinAFConfig(SERVO_PORT[this->servo],SERVO_SOU_PIN[this->servo],SERVO_AF_TIM[this->servo]); //GPIO复用为定时器X输出

	TIM_BaseInitStructure.TIM_Period                = 19999;
	TIM_BaseInitStructure.TIM_Prescaler             = 167;
	TIM_BaseInitStructure.TIM_ClockDivision         = TIM_CKD_DIV1;
	TIM_BaseInitStructure.TIM_CounterMode           = TIM_CounterMode_Up;
	TIM_BaseInitStructure.TIM_RepetitionCounter     = 0;

	TIM_TimeBaseInit(SERVO_TIM[this->servo], &TIM_BaseInitStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; 
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0; 
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; 

	if(this->servo == SERVO2 || SERVO3)
	{
		TIM_OC1Init(SERVO_TIM[this->servo], &TIM_OCInitStructure);
		TIM_OC1PreloadConfig(SERVO_TIM[this->servo], TIM_OCPreload_Enable);
	}

	if(this->servo == SERVO1 || SERVO4)
	{
		TIM_OC2Init(SERVO_TIM[this->servo], &TIM_OCInitStructure);
		TIM_OC2PreloadConfig(SERVO_TIM[this->servo], TIM_OCPreload_Enable);
	}

	TIM_ARRPreloadConfig(SERVO_TIM[this->servo], ENABLE);

//	TIM_CtrlPWMOutputs(SERVO_TIM[this->servo], ENABLE);
	TIM_Cmd(SERVO_TIM[this->servo], ENABLE);
}

/// \ Rotation Angle function
///	\ angle: rotation Angle
/// \ return nothing
void Servo::pos(uint32_t angle)
{ 
	float angle_s = 0.0;
	angle_s = ((angle+servo_data_)/90.0)*1000.0 + 1500.0;
	if(this->servo == SERVO1|| this->servo == SERVO4)
	{
		TIM_SetCompare2(SERVO_TIM[this->servo], angle_s);
	}

	if(this->servo == SERVO2 || this->servo == SERVO3)
	{
		TIM_SetCompare1(SERVO_TIM[this->servo], angle_s);
	}
}
/// \ Movement function
///	\ pwm: PWM value
/// \ return nothing
void Servo::spin(uint32_t pwm)
{
  if(this->servo == SERVO1 || this->servo == SERVO4)
	{
		TIM_SetCompare2(SERVO_TIM[this->servo], pwm);
	}

	if(this->servo == SERVO2 || this->servo == SERVO3)
	{
		TIM_SetCompare1(SERVO_TIM[this->servo], pwm);
	}
}
/// \ Update the redirection initialization function
///	\ servo_data: Turn to initial Settings
/// \ return nothing
void Servo::updateConstants(float servo_data)
{
    servo_data_ = servo_data;
}
