#ifndef _SERVO_H_
#define _SERVO_H_

#include "pconfig.h"

class Servo 
{
	public:
			Servo();
			void update(Servo_TypeDef servo_);
			void init();
			void pos(uint32_t angle);
			void spin(uint32_t pwm);
	        void updateConstants(float servo_data);
	private:
			Servo_TypeDef servo;
	        float servo_data_;
};

#endif //_SERVO_H_
