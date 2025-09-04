#ifdef __cplusplus
extern "C" {
#endif

#ifndef __RS485_H
#define __RS485_H			 
#include "pconfig.h"	

void RS485_Init(u32 bound);	
void RS485_TxRx_EN(u8 TxRx_En);
void RS485_printf(char* fmt,...);  
void RS485_Receive_Data(u8 *buf,u8 *len);
	
	
#endif		
#ifdef __cplusplus
}
#endif