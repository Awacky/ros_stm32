#ifdef __cplusplus
extern "C" {
#endif


#ifndef _WS2812_H
#define _WS2812_H

#include "pconfig.h"
#include "string.h "
void WS2812_Init_1(void);
void WS2812_Init_2(void);
void OperatingFun(WS2812_TypeDef ledType,uint16_t InputColor,uint16_t LenNum,uint16_t delay_data,uint16_t MainMode);

#endif


#ifdef __cplusplus
}
#endif

