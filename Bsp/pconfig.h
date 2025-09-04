#ifndef _GPIO_CONFIG_H_
#define _GPIO_CONFIG_H_
//SYSCLK（系统时钟） =168MHz
//AHB 总线时钟(HCLK=SYSCLK) =168MHz
//APB1 总线时钟(PCLK1=SYSCLK/4) =42MHz
//APB2 总线时钟(PCLK2=SYSCLK/2) =84MHz
//PLL 主时钟 =168MHz
#include <errno.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <math.h>
#include "stm32f4xx.h" 
#include "millisecondtimer.h"

#define PI      3.1415926

#define G_TO_ACCEL 9.81
#define DEG_TO_RAD 0.01745329
#define MGAUSS_TO_UTESLA 0.1
#define UTESLA_TO_TESLA 0.000001

#define GY85_ACCEL_SCALE 1 / 256 // LSB/g
#define GY85_GYRO_SCALE 1 / 14.375 // LSB/(deg/s)
#define GY85_MAG_SCALE 0.92 * MGAUSS_TO_UTESLA // uT/LSB

//加速度计灵敏度 2^15/2g(加速度传感器量程值,±2,±4,±8,±16)
//  32768/16 =2048
#define MPU9250_ACCEL_SCALE 1 / 2048 // LSB/g
//陀螺仪灵敏度 2^15/250g(加速度传感器量程值,±250,±500,±1000,±2000)
//  32768/2000 =16.384
#define MPU9250_GYRO_SCALE 1 / 16.384// LSB/(deg/s)

#define MPU9250_MAG_SCALE 0.6 // uT/LSB

#define MPU6050_ACCEL_SCALE 1 / 2048 // LSB/g
#define MPU6050_GYRO_SCALE 1 / 16.384 // LSB/(deg/s)
#define MPU6050_MAG_SCALE 0.285 // uT/LSB

#define K_P    0.3								//P constant
#define K_I    0.1							  //I constant
#define K_D    0.1								//D constant

/** motor param **/
#define PWM_BITS        8
#define MAX_PWM         255
#define MAX_RPM         280 			//motor's maximum RPM	//电机的最高转速
#define COUNTS_PER_REV  937.2 		  	//wheel encoder's no of ticks per rev(gear_ratio * pulse_per_rev)轮编码器每转速的滴答数
#define WHEEL_DIAMETER  0.065			//wheel's diameter in meters车轮直径(米)
#define LR_WHEELS_DISTANCE 0.22         //左右车轮距离
#define FR_WHEELS_DISTANCE 0.27         //前后车轮距离

#define 	USE_SERIAL1
#define 	USE_SERIAL2
#define 	USE_SERIAL3
#define  	USE_MOTOR1
#define  	USE_MOTOR2
#define 	USE_ENCODER1
#define 	USE_ENCODER2
#define 	USE_I2C
#define 	USE_SERVO1
#define 	USE_SERVO2
#define 	USE_SONAR
/** --------Serial Config-------- **/
/** --------串口1初始化   -------- **/
typedef enum {
	SERIAL1 = 0,
	SERIAL_END = 1
}Serial_TypeDef; 

#define SERIALn							    1
#define STARBOT_SERIAL1						USART1
#define STARBOT_SERIAL1_IRQ					USART1_IRQn
#define STARBOT_SERIAL1_CLK             	RCC_APB2Periph_USART1
#define STARBOT_SERIAL1_GPIO_CLK          	RCC_AHB1Periph_GPIOA
#define STARBOT_SERIAL1_GPIO_PORT        	GPIOA
#define STARBOT_SERIAL1_TX_PIN            	GPIO_Pin_9
#define STARBOT_SERIAL1_RX_PIN            	GPIO_Pin_10
#define STARBOT_SERIAL1_NVIC				1

/** -----------Motor Config ---------**/ 
/**           电机GPIO及PWM配置       **/
typedef enum {
	MOTOR1 = 0, //left back
	MOTOR2 = 1, //right back
	MOTOR3 = 2, //right front
	MOTOR4 = 3, //left front
	MOTOR_END = 4
}Motor_TypeDef; 

#define MOTORn						        4

#define STARBOT_MOTOR1_A_PIN		 		GPIO_Pin_13
#define STARBOT_MOTOR1_A_PINSOU		 		GPIO_PinSource13
#define STARBOT_MOTOR1_A_GPIO_PORT	 		GPIOE
#define STARBOT_MOTOR1_A_GPIO_CLK	 		RCC_AHB1Periph_GPIOE
#define STARBOT_MOTOR1_B_PIN   	 	   	 	GPIO_Pin_11
#define STARBOT_MOTOR1_B_PINSOU		 		GPIO_PinSource11
#define STARBOT_MOTOR1_B_GPIO_PORT	 		GPIOE
#define STARBOT_MOTOR1_B_GPIO_CLK	 		RCC_AHB1Periph_GPIOE
#define STARBOT_MOTOR1_TIM            		TIM1
#define STARBOT_MOTOR1_TIM_CLK        		RCC_APB2Periph_TIM1
#define STARBOT_MOTOR1_A_CHANNEL			TIM_Channel_3
#define STARBOT_MOTOR1_B_CHANNEL			TIM_Channel_2
#define STARBOT_MOTOR1_AF_TIM               GPIO_AF_TIM1

#define STARBOT_MOTOR2_A_PIN		 		GPIO_Pin_14
#define STARBOT_MOTOR2_A_PINSOU		 		GPIO_PinSource14
#define STARBOT_MOTOR2_A_GPIO_PORT	 		GPIOE
#define STARBOT_MOTOR2_A_GPIO_CLK	 		RCC_AHB1Periph_GPIOE
#define STARBOT_MOTOR2_B_PIN   	 	   	 	GPIO_Pin_9
#define STARBOT_MOTOR2_B_PINSOU		 		GPIO_PinSource9
#define STARBOT_MOTOR2_B_GPIO_PORT	 		GPIOE
#define STARBOT_MOTOR2_B_GPIO_CLK	 		RCC_AHB1Periph_GPIOE
#define STARBOT_MOTOR2_TIM            		TIM1
#define STARBOT_MOTOR2_TIM_CLK        		RCC_APB2Periph_TIM1
#define STARBOT_MOTOR2_A_CHANNEL			TIM_Channel_4
#define STARBOT_MOTOR2_B_CHANNEL			TIM_Channel_1
#define STARBOT_MOTOR2_AF_TIM               GPIO_AF_TIM1

#define STARBOT_MOTOR3_A_PIN		 		GPIO_Pin_6
#define STARBOT_MOTOR3_A_PINSOU		 		GPIO_PinSource6
#define STARBOT_MOTOR3_A_GPIO_PORT	 		GPIOC
#define STARBOT_MOTOR3_A_GPIO_CLK	 		RCC_AHB1Periph_GPIOC
#define STARBOT_MOTOR3_B_PIN   	 	   	 	GPIO_Pin_7
#define STARBOT_MOTOR3_B_PINSOU		 		GPIO_PinSource7
#define STARBOT_MOTOR3_B_GPIO_PORT	 		GPIOC
#define STARBOT_MOTOR3_B_GPIO_CLK	 		RCC_AHB1Periph_GPIOC
#define STARBOT_MOTOR3_TIM            		TIM8
#define STARBOT_MOTOR3_TIM_CLK        		RCC_APB2Periph_TIM8
#define STARBOT_MOTOR3_A_CHANNEL			TIM_Channel_1
#define STARBOT_MOTOR3_B_CHANNEL			TIM_Channel_2
#define STARBOT_MOTOR3_AF_TIM               GPIO_AF_TIM8

//PA8 TIM_CH1 TIM_CH1N
#define STARBOT_MOTOR4_A_PIN		 		GPIO_Pin_9
#define STARBOT_MOTOR4_A_PINSOU		 		GPIO_PinSource9
#define STARBOT_MOTOR4_A_GPIO_PORT	 		GPIOC
#define STARBOT_MOTOR4_A_GPIO_CLK	 		RCC_AHB1Periph_GPIOC
#define STARBOT_MOTOR4_B_PIN   	 	   	 	GPIO_Pin_8
#define STARBOT_MOTOR4_B_PINSOU		 		GPIO_PinSource8
#define STARBOT_MOTOR4_B_GPIO_PORT	 		GPIOC
#define STARBOT_MOTOR4_B_GPIO_CLK	 		RCC_AHB1Periph_GPIOC
#define STARBOT_MOTOR4_TIM            		TIM8
#define STARBOT_MOTOR4_TIM_CLK        		RCC_APB2Periph_TIM8
#define STARBOT_MOTOR4_A_CHANNEL			TIM_Channel_4
#define STARBOT_MOTOR4_B_CHANNEL			TIM_Channel_3
#define STARBOT_MOTOR4_AF_TIM               GPIO_AF_TIM8

/** ----------  PID config  ------------ **/
typedef enum {
	Motor_PID1 = 0,
	Motor_PID2 = 1,
	Motor_PID3 = 2,
	Motor_PID4 = 3,
	Motor_PID_END = 4
}PID_TypeDef; 
/** ----------  Encoder config  ------------ **/
/** ----------  电机编码器配置   ------------ **/
typedef enum {
	ENCODER1 = 0,
	ENCODER2 = 1,
	ENCODER3 = 2,
	ENCODER4 = 3,
	ENCODER_END = 4
}Encoder_TypeDef; 
#define ENCODER_TIM_PERIOD 					(u16)(65535)   //不可大于65535 因为定时器是16位的。
#define ENCODERn 					        4

#define STARBOT_ENCODER1_A_PIN           	GPIO_Pin_0
#define STARBOT_ENCODER1_A_GPIO_PORT      	GPIOA
#define STARBOT_ENCODER1_A_GPIO_PinSource 	GPIO_PinSource0
#define STARBOT_ENCODER1_A_GPIO_CLK    		RCC_AHB1Periph_GPIOA
#define STARBOT_ENCODER1_B_PIN           	GPIO_Pin_1
#define STARBOT_ENCODER1_B_GPIO_PORT   		GPIOA
#define STARBOT_ENCODER1_B_GPIO_PinSource 	GPIO_PinSource1
#define STARBOT_ENCODER1_B_GPIO_CLK    		RCC_AHB1Periph_GPIOA
#define STARBOT_ENCODER1_TIM				TIM5
#define STARBOT_ENCODER1_TIM_CLK 			RCC_APB1Periph_TIM5
#define STARBOT_ENCODER1_GPIO_AF_TIM      	GPIO_AF_TIM5

#define STARBOT_ENCODER2_A_PIN           	GPIO_Pin_5
#define STARBOT_ENCODER2_A_GPIO_PORT      	GPIOA
#define STARBOT_ENCODER2_A_GPIO_PinSource 	GPIO_PinSource5
#define STARBOT_ENCODER2_A_GPIO_CLK    		RCC_AHB1Periph_GPIOA
#define STARBOT_ENCODER2_B_PIN           	GPIO_Pin_3
#define STARBOT_ENCODER2_B_GPIO_PORT   		GPIOB
#define STARBOT_ENCODER2_B_GPIO_PinSource 	GPIO_PinSource3
#define STARBOT_ENCODER2_B_GPIO_CLK    		RCC_AHB1Periph_GPIOB
#define STARBOT_ENCODER2_TIM				TIM2
#define STARBOT_ENCODER2_TIM_CLK 			RCC_APB1Periph_TIM2
#define STARBOT_ENCODER2_GPIO_AF_TIM      	GPIO_AF_TIM2

#define STARBOT_ENCODER3_A_PIN           	GPIO_Pin_6
#define STARBOT_ENCODER3_A_GPIO_PORT      	GPIOA
#define STARBOT_ENCODER3_A_GPIO_PinSource 	GPIO_PinSource6
#define STARBOT_ENCODER3_A_GPIO_CLK    		RCC_AHB1Periph_GPIOA
#define STARBOT_ENCODER3_B_PIN           	GPIO_Pin_7
#define STARBOT_ENCODER3_B_GPIO_PORT   		GPIOA
#define STARBOT_ENCODER3_B_GPIO_PinSource 	GPIO_PinSource7
#define STARBOT_ENCODER3_B_GPIO_CLK    		RCC_AHB1Periph_GPIOA
#define STARBOT_ENCODER3_TIM				TIM3
#define STARBOT_ENCODER3_TIM_CLK 			RCC_APB1Periph_TIM3
#define STARBOT_ENCODER3_GPIO_AF_TIM      	GPIO_AF_TIM3

#define STARBOT_ENCODER4_A_PIN           	GPIO_Pin_13
#define STARBOT_ENCODER4_A_GPIO_PORT      	GPIOD
#define STARBOT_ENCODER4_A_GPIO_PinSource 	GPIO_PinSource13
#define STARBOT_ENCODER4_A_GPIO_CLK    		RCC_AHB1Periph_GPIOD
#define STARBOT_ENCODER4_B_PIN           	GPIO_Pin_12
#define STARBOT_ENCODER4_B_GPIO_PORT   		GPIOD
#define STARBOT_ENCODER4_B_GPIO_PinSource 	GPIO_PinSource12
#define STARBOT_ENCODER4_B_GPIO_CLK    		RCC_AHB1Periph_GPIOD
#define STARBOT_ENCODER4_TIM				TIM4
#define STARBOT_ENCODER4_TIM_CLK 			RCC_APB1Periph_TIM4
#define STARBOT_ENCODER4_GPIO_AF_TIM      	GPIO_AF_TIM4

/** LED config **/
typedef enum {
	LED_R = 0,
	LED_G = 1,
	LED_B = 2,
	LED_END = 3
}LED_TypeDef; 

#define LEDRn						    3
#define STARBOT_LED_R_GPIO_PORT			GPIOA
#define STARBOT_LED_R_GPIO_CLK			RCC_AHB1Periph_GPIOA
#define STARBOT_LED_R_PIN				GPIO_Pin_4
#define STARBOT_LED_G_GPIO_PORT			GPIOC
#define STARBOT_LED_G_GPIO_CLK			RCC_AHB1Periph_GPIOC
#define STARBOT_LED_G_PIN				GPIO_Pin_1
#define STARBOT_LED_B_GPIO_PORT			GPIOA
#define STARBOT_LED_B_GPIO_CLK			RCC_AHB1Periph_GPIOA
#define STARBOT_LED_B_PIN				GPIO_Pin_3
/** Beep config **/
typedef enum {
	Beep = 0,
	Beep_END = 3
}Beep_TypeDef; 

#define STARBOT_Beep_PIN				GPIO_Pin_2
#define STARBOT_Beep_GPIO_PORT			GPIOE
#define STARBOT_Beep_GPIO_CLK			RCC_AHB1Periph_GPIOE

/** ADC config **/
typedef enum {
	M_ADC1 = 0,
	M_ADC2 = 1,
	M_ADC_END = 2
}M_ADC_TypeDef; 
#define ADC1_DR_ADDRESS           		((u32)ADC1+0x4c)
#define ADCRn 					      	2
#define STARBOT_ADC1_PIN				GPIO_Pin_2
#define STARBOT_ADC1_GPIO_PORT			GPIOA
#define STARBOT_ADC1_GPIO_CLK			RCC_AHB1Periph_GPIOA
#define STARBOT_ADC1_CHANNEL         	ADC_Channel_2

#define STARBOT_ADC2_PIN				GPIO_Pin_0
#define STARBOT_ADC2_GPIO_PORT			GPIOC
#define STARBOT_ADC2_GPIO_CLK			RCC_AHB1Periph_GPIOC
#define STARBOT_ADC2_CHANNEL         	ADC_Channel_10

/** Sonar config **/
typedef enum {
	Sonar1 = 0,
	Sonar2 = 1,
	Sonar3 = 2,
	Sonar_END = 3
}Sonar_TypeDef; 
#define SONARn 											3
#define STARBOT_SONAR1_TRIG_PIN							GPIO_Pin_3
#define STARBOT_SONAR1_ECHO_PIN							GPIO_Pin_4
#define STARBOT_SONAR1_GPIO_PORT						GPIOE
#define STARBOT_SONAR1_GPIO_CLK							RCC_AHB1Periph_GPIOE
#define STARBOT_SONAR1_TIM								TIM7
#define STARBOT_SONAR1_TIM_CLK							RCC_APB1Periph_TIM7
#define STARBOT_SONAR1_TIM_IRQ          				TIM7_IRQn

#define STARBOT_SONAR2_TRIG_PIN							GPIO_Pin_4
#define STARBOT_SONAR2_ECHO_PIN							GPIO_Pin_5
#define STARBOT_SONAR2_GPIO_PORT						GPIOE
#define STARBOT_SONAR2_GPIO_CLK							RCC_AHB1Periph_GPIOE
#define STARBOT_SONAR2_TIM								TIM7
#define STARBOT_SONAR2_TIM_CLK							RCC_APB1Periph_TIM7
#define STARBOT_SONAR2_TIM_IRQ          				TIM7_IRQn

#define STARBOT_SONAR3_TRIG_PIN							GPIO_Pin_8
#define STARBOT_SONAR3_ECHO_PIN							GPIO_Pin_9
#define STARBOT_SONAR3_GPIO_PORT						GPIOB
#define STARBOT_SONAR3_GPIO_CLK							RCC_AHB1Periph_GPIOB	
#define STARBOT_SONAR3_TIM								TIM7
#define STARBOT_SONAR3_TIM_CLK							RCC_APB1Periph_TIM7
#define STARBOT_SONAR3_TIM_IRQ							TIM7_IRQn


/** Servo Config **/
typedef enum {
	SERVO1 = 0,
	SERVO2 = 1,
	SERVO3 = 2,
	SERVO4 = 3,
	SERVO_END = 4
}Servo_TypeDef; 

#define SERVOn 							4
#define MAX_ANGLE						270
#define STARBOT_SERVO1_PIN				GPIO_Pin_6
#define STARBOT_SERVO1_SOUPIN     		GPIO_PinSource6
#define STARBOT_SERVO1_GPIO_PORT		GPIOE
#define STARBOT_SERVO1_TIM				TIM9
#define STARBOT_SERVO1_AFTIM      		GPIO_AF_TIM9
#define STARBOT_SERVO1_GPIO_CLK			RCC_AHB1Periph_GPIOE
#define STARBOT_SERVO1_TIM_CLK			RCC_APB2Periph_TIM9


#define STARBOT_SERVO2_PIN				GPIO_Pin_5
#define STARBOT_SERVO2_SOUPIN     		GPIO_PinSource5 
#define STARBOT_SERVO2_GPIO_PORT		GPIOE
#define STARBOT_SERVO2_TIM				TIM9
#define STARBOT_SERVO2_AFTIM        	GPIO_AF_TIM9
#define STARBOT_SERVO2_GPIO_CLK			RCC_AHB1Periph_GPIOE
#define STARBOT_SERVO2_TIM_CLK			RCC_APB2Periph_TIM9

#define STARBOT_SERVO3_PIN				GPIO_Pin_14
#define STARBOT_SERVO3_SOUPIN     		GPIO_PinSource14
#define STARBOT_SERVO3_GPIO_PORT  		GPIOB
#define STARBOT_SERVO3_TIM				TIM12
#define STARBOT_SERVO3_AFTIM        	GPIO_AF_TIM12
#define STARBOT_SERVO3_GPIO_CLK			RCC_AHB1Periph_GPIOB
#define STARBOT_SERVO3_TIM_CLK			RCC_APB1Periph_TIM12 

#define STARBOT_SERVO4_PIN				GPIO_Pin_15
#define STARBOT_SERVO4_SOUPIN     		GPIO_PinSource15
#define STARBOT_SERVO4_GPIO_PORT  		GPIOB
#define STARBOT_SERVO4_TIM				TIM12
#define STARBOT_SERVO4_AFTIM      		GPIO_AF_TIM12
#define STARBOT_SERVO4_GPIO_CLK			RCC_AHB1Periph_GPIOB
#define STARBOT_SERVO4_TIM_CLK			RCC_APB1Periph_TIM12


/** IIC Config **/
typedef enum {
	IMU_N = 0,
	IMU_W = 1,
	OLED_S = 2,
	IIC_END = 3
}IIC_TypeDef; 

#define IICn 							3
#define STARBOT_IMU_N_SCL_PIN			GPIO_Pin_7
#define STARBOT_IMU_N_SDA_PIN			GPIO_Pin_4
#define STARBOT_IMU_N_SCL_PORT			GPIOB
#define STARBOT_IMU_N_SDA_PORT			GPIOD
#define STARBOT_IMU_N_SCL_CLK    		RCC_AHB1Periph_GPIOB
#define STARBOT_IMU_N_SDA_CLK    		RCC_AHB1Periph_GPIOD
         

#define STARBOT_IMU_W_SCL_PIN			GPIO_Pin_7
#define STARBOT_IMU_W_SDA_PIN			GPIO_Pin_4
#define STARBOT_IMU_W_SCL_PORT			GPIOD
#define STARBOT_IMU_W_SDA_PORT			GPIOB
#define STARBOT_IMU_W_SCL_CLK    		RCC_AHB1Periph_GPIOD
#define STARBOT_IMU_W_SDA_CLK    		RCC_AHB1Periph_GPIOB


#define STARBOT_OLED_SCL_PIN			GPIO_Pin_1
#define STARBOT_OLED_SDA_PIN			GPIO_Pin_0
#define STARBOT_OLED_SCL_PORT			GPIOD
#define STARBOT_OLED_SDA_PORT			GPIOD
#define STARBOT_OLED_SCL_CLK    		RCC_AHB1Periph_GPIOD
#define STARBOT_OLED_SDA_CLK    		RCC_AHB1Periph_GPIOD
struct imu_data
{
	  double x;
	  double y;
	  double z;
};
struct imu_data_s
{
	  short x;
	  short y;
	  short z;
};
struct imu_check
{
	  int acc;
	  int gyro;
	  int magn;
};
/** POWER_KEY Config **/
typedef enum {
	POWER_KEY1 = 0,
	POWER_KEY2 = 1,
	POWER_KEY3 = 2,
	POWER_KEY_END = 3
}POWER_KEY_TypeDef; 

#define POWER_KEYn 						3
#define STARBOT_POWER_KEY_PORT			GPIOD
#define STARBOT_POWER_KEY_CLK    		RCC_AHB1Periph_GPIOD
#define STARBOT_POWER_KEY1_PIN			GPIO_Pin_10         
#define STARBOT_POWER_KEY2_PIN			GPIO_Pin_11
#define STARBOT_POWER_KEY3_PIN			GPIO_Pin_14

#define STARBOT_EMERGENCY_STOP_PORT		GPIOD
#define STARBOT_EMERGENCY_STOP_CLK    	RCC_AHB1Periph_GPIOD
#define STARBOT_EMERGENCY_STOP_PIN		GPIO_Pin_3         

/** WS2812 Config **/
typedef enum {
	WS2812_1 = 0,
	WS2812_2 = 1,
	WS2812_END = 2
}WS2812_TypeDef; 

#define WS2812LEDn						50
#define WS2812n 						2
#define STARBOT_WS2812_1_GPIO_PORT	 	GPIOA
#define STARBOT_WS2812_1_TIM            TIM3
#define STARBOT_WS2812_1_DMA_Stream 	DMA1_Stream4
#define STARBOT_WS2812_1_PIN		 	GPIO_Pin_6
#define STARBOT_WS2812_1_PINSOU		 	GPIO_PinSource6
#define STARBOT_WS2812_1_GPIO_CLK		RCC_AHB1Periph_GPIOA
#define STARBOT_WS2812_1_TIM_CLK        RCC_APB1Periph_TIM3
#define STARBOT_WS2812_1_AF_TIM         GPIO_AF_TIM3
#define STARBOT_WS2812_1_DMA_CLK        RCC_AHB1Periph_DMA1
#define STARBOT_WS2812_1_DMA_CHANNEL	DMA_Channel_5
#define STARBOT_WS2812_1_TIM_DMA_CC 	TIM_DMA_CC1
#define STARBOT_WS2812_1_DMA_TCIF		DMA_FLAG_TCIF4

#define STARBOT_WS2812_2_GPIO_PORT	 	GPIOD
#define STARBOT_WS2812_2_TIM            TIM4
#define STARBOT_WS2812_2_DMA_Stream 	DMA1_Stream0
#define STARBOT_WS2812_2_PIN		 	GPIO_Pin_12
#define STARBOT_WS2812_2_PINSOU		 	GPIO_PinSource12
#define STARBOT_WS2812_2_GPIO_CLK		RCC_AHB1Periph_GPIOD
#define STARBOT_WS2812_2_TIM_CLK        RCC_APB1Periph_TIM4
#define STARBOT_WS2812_2_AF_TIM         GPIO_AF_TIM4
#define STARBOT_WS2812_2_DMA_CLK        RCC_AHB1Periph_DMA1
#define STARBOT_WS2812_2_DMA_CHANNEL	DMA_Channel_2
#define STARBOT_WS2812_2_TIM_DMA_CC 	TIM_DMA_CC1
#define STARBOT_WS2812_2_DMA_TCIF		DMA_FLAG_TCIF0 
/** PSTWO Config **/

#define STARBOT_PSTWO_CS_PORT				GPIOB
#define STARBOT_PSTWO_CS_CLK    			RCC_AHB1Periph_GPIOB
#define STARBOT_PSTWO_CS_PIN				GPIO_Pin_10         

#define STARBOT_PSTWO_SCL_PORT				GPIOE
#define STARBOT_PSTWO_SCL_CLK    			RCC_AHB1Periph_GPIOE
#define STARBOT_PSTWO_SCL_PIN				GPIO_Pin_15  

#define STARBOT_PSTWO_DI_PORT				GPIOE
#define STARBOT_PSTWO_DI_CLK    			RCC_AHB1Periph_GPIOE
#define STARBOT_PSTWO_DI_PIN				GPIO_Pin_10  

#define STARBOT_PSTWO_DO_PORT				GPIOB
#define STARBOT_PSTWO_DO_CLK    			RCC_AHB1Periph_GPIOB
#define STARBOT_PSTWO_DO_PIN				GPIO_Pin_11  

#define STARBOT_PSTWO_INT_PORT				GPIOE
#define STARBOT_PSTWO_INT_CLK    			RCC_AHB1Periph_GPIOE
#define STARBOT_PSTWO_INT_PIN				GPIO_Pin_12

typedef struct _Moto_
{
	float Current_Rpm1;
	float Current_Rpm2;
	float Current_Rpm3;
	float Current_Rpm4;
	float MotorEncoder1;
	float MotorEncoder2;
	float MotorEncoder3;
	float MotorEncoder4;
}_Moto_Str;
typedef struct _PidMoto_
{
	short Output_PWM;
	float L_Error_Motor;
	float LL_Error_Motor;
}_PID_Str;
typedef struct SonarDate_t
{
	float Sonar1;
	float Sonar2;
}SonarDate;

extern _Moto_Str Motor_Rpm;
///////////////////////IO REMAP///////////////////////////
#define BITBAND(addr, bitnum) 		((addr & 0xF0000000)+0x2000000+((addr &0xFFFFF)<<5)+(bitnum<<2)) 
#define MEM_ADDR(addr)              *((volatile unsigned long  *)(addr)) 
#define BIT_ADDR(addr, bitnum)   	MEM_ADDR(BITBAND(addr, bitnum)) 
//IO口地址映射
#define GPIOA_ODR_Addr    (GPIOA_BASE+20) //0x40020014
#define GPIOB_ODR_Addr    (GPIOB_BASE+20) //0x40020414 
#define GPIOC_ODR_Addr    (GPIOC_BASE+20) //0x40020814 
#define GPIOD_ODR_Addr    (GPIOD_BASE+20) //0x40020C14 
#define GPIOE_ODR_Addr    (GPIOE_BASE+20) //0x40021014 
#define GPIOF_ODR_Addr    (GPIOF_BASE+20) //0x40021414    
#define GPIOG_ODR_Addr    (GPIOG_BASE+20) //0x40021814   
#define GPIOH_ODR_Addr    (GPIOH_BASE+20) //0x40021C14    
#define GPIOI_ODR_Addr    (GPIOI_BASE+20) //0x40022014     

#define GPIOA_IDR_Addr    (GPIOA_BASE+16) //0x40020010 
#define GPIOB_IDR_Addr    (GPIOB_BASE+16) //0x40020410 
#define GPIOC_IDR_Addr    (GPIOC_BASE+16) //0x40020810 
#define GPIOD_IDR_Addr    (GPIOD_BASE+16) //0x40020C10 
#define GPIOE_IDR_Addr    (GPIOE_BASE+16) //0x40021010 
#define GPIOF_IDR_Addr    (GPIOF_BASE+16) //0x40021410 
#define GPIOG_IDR_Addr    (GPIOG_BASE+16) //0x40021810 
#define GPIOH_IDR_Addr    (GPIOH_BASE+16) //0x40021C10 
#define GPIOI_IDR_Addr    (GPIOI_BASE+16) //0x40022010 
 
//IO口操作,只对单一的IO口!
//确保n的值小于16!
#define PAout(n)   BIT_ADDR(GPIOA_ODR_Addr,n)   
#define PAin(n)    BIT_ADDR(GPIOA_IDR_Addr,n)  

#define PBout(n)   BIT_ADDR(GPIOB_ODR_Addr,n)   
#define PBin(n)    BIT_ADDR(GPIOB_IDR_Addr,n)   

#define PCout(n)   BIT_ADDR(GPIOC_ODR_Addr,n)   
#define PCin(n)    BIT_ADDR(GPIOC_IDR_Addr,n)   

#define PDout(n)   BIT_ADDR(GPIOD_ODR_Addr,n)  
#define PDin(n)    BIT_ADDR(GPIOD_IDR_Addr,n)   

#define PEout(n)   BIT_ADDR(GPIOE_ODR_Addr,n)  
#define PEin(n)    BIT_ADDR(GPIOE_IDR_Addr,n)   

#define PFout(n)   BIT_ADDR(GPIOF_ODR_Addr,n)  
#define PFin(n)    BIT_ADDR(GPIOF_IDR_Addr,n)  

#define PGout(n)   BIT_ADDR(GPIOG_ODR_Addr,n)  
#define PGin(n)    BIT_ADDR(GPIOG_IDR_Addr,n) 

#define PHout(n)   BIT_ADDR(GPIOH_ODR_Addr,n)  
#define PHin(n)    BIT_ADDR(GPIOH_IDR_Addr,n)

#define PIout(n)   BIT_ADDR(GPIOI_ODR_Addr,n)
#define PIin(n)    BIT_ADDR(GPIOI_IDR_Addr,n)


#endif // _CONFIG_H_

