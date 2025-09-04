#ifdef __cplusplus
extern "C" {
#endif

	#ifndef _BUTTON_H_
	#define _BUTTON_H_

	#include "pconfig.h"
	/*下面的方式是通过直接操作库函数方式读取IO*/
	#define KEY0 		GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_4)
	#define KEY1 		GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_5)
	#define KEY2 		GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_7)
	void ButtonInit(void);
	u8 ButtonScan(u8 mode); 
	#endif //_BUTTON_H_
	
#ifdef __cplusplus
}
#endif	
