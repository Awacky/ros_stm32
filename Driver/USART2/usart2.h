#ifdef __cplusplus
extern "C" {
#endif
	
#ifndef __USART2_H
#define __USART2_H
#include "stdio.h"	
#include "stm32f4xx.h"

#define USART2_REC_LEN  			200  	//定义最大接收字节数 200
#define USART2_RECEIVE_BUF_LENGTH   896

extern char  USART2_RX_BUF[USART2_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16   USART2_RX_STA;         		//接收状态标记	
//如果想串口中断接收，请不要注释以下宏定义

extern u16 usart2_send_buf_length;
extern u8 usart2_send_buf[];
extern u16 usart2_rx_buf_length;
extern u8 usart2_rx_buf[];
extern u8 usart2_rx_irq_updata_user_reset_status;
extern u8 usart2_tx_irq_updata_user_reset_status;

void USART2_Init(int baudrate);
void USART2_DMA_Init(void);
void USART2_DataFrame_Send (unsigned char *send_buf,int length);
void u2_printf(char* fmt,...)  ;
#endif
#ifdef __cplusplus
}
#endif


