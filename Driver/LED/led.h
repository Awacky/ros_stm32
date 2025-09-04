#ifndef _LED_H_
#define _LED_H_

#include "pconfig.h"

class LED 
{
	public:
		void init();
		void on_off(LED_TypeDef Type,bool status) ;
		void Flashing(LED_TypeDef Type,int bunmber);
};

#endif //_LED_H_
