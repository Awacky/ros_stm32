#ifdef __cplusplus
extern "C" {
#endif
	
#ifndef __UART4_H
#define __UART4_H
#include "stdio.h"	
#include "stm32f4xx.h"

#define UART4_REC_LEN  			200  	//定义最大接收字节数 200
#define UART4_RECEIVE_BUF_LENGTH 896

extern char  UART4_RX_BUF[UART4_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 UART4_RX_STA;         		//接收状态标记	
//如果想串口中断接收，请不要注释以下宏定义

extern u16 uart4_send_buf_length;
extern u8 uart4_send_buf[];
extern u16 uart4_rx_buf_length;
extern u8 uart4_rx_buf[];
extern u8 uart4_rx_irq_updata_user_reset_status;
extern u8 uart4_tx_irq_updata_user_reset_status;

void UART4_Init(u8 baudrate_index);
void UART4_DMA_Init(void);
void UART4_DataFrame_Send (unsigned char *send_buf,int length);
void u3_printf(char* fmt,...)  ;
#endif
#ifdef __cplusplus
}
#endif


