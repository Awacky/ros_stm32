#ifdef __cplusplus
extern "C" {
#endif

#ifndef __SONAR_H
#define __SONAR_H

#include "pconfig.h"

void Sonar_1_TRIG_Init(void);
void Sonar_1_TRIG_Enabled(void);
void Sonar1_TIM11_Init(u16 arr,u16 psc);

void Sonar_2_TRIG_Init(void);
void Sonar_2_TRIG_Enabled(void);
void Sonar2_TIM10_Init(u16 arr,u16 psc);
void Sonar_Init(uint8_t SonarID);

SonarDate GetSonarValue(uint8_t Num,uint8_t SonarID);

#endif

#ifdef __cplusplus
}
#endif