#ifndef _MOTOR_H_
#define _MOTOR_H_

#include "pconfig.h"

#define constrain(amt,low,high) \
	((amt)<(low)?(low):((amt)>(high)?(high):(amt)))

class Motor {
	public:
		Motor_TypeDef motor_;
		void update(Motor_TypeDef motor,int arr,int psc,int is_direction,int Motor_drive_type);
		Motor();
		void init();
		void spin(int pwm);

	private:
		uint32_t arr_;
		uint32_t psc_;
		int Motor_drive_type_;
		int is_direction_;
		void motor_pwm_init(); 
};

#endif //_MOTOR_H_
