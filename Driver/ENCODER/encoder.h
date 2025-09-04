#ifndef _ENCODER_H_
#define _ENCODER_H_
#include "pconfig.h"
class Encoder {
	public:
		
	    void update(Encoder_TypeDef encoder);
		Encoder();
		void init(void);
	private:
		Encoder_TypeDef encoder_;
};

#endif //_MOTOR_H_
