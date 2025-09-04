#ifdef __cplusplus
extern "C" {
#endif

#ifndef _TIME6_H_
#define _TIME6_H_

#include "pconfig.h"
	
void BaseBoard_TIM6_Init(u16 arr,u16 psc);
void SetTime_counts_per_rev(const float intput);
float GetTime_counts_per_rev(void);	
#endif

#ifdef __cplusplus
}
#endif

