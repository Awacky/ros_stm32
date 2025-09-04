#ifndef _BEEP_H_
#define _BEEP_H_

#include "pconfig.h"

class BEEP
{
	public:
		BEEP();
		void init();    					//蜂鸣器初始化函数
		void on_off(bool status);  //蜂鸣器开、关
	  void flashing(int Delay_s,int bunmber);
};
#endif
