#ifdef __cplusplus
extern "C" {
#endif
	
#ifndef __UART5_H
#define __UART5_H
#include "stdio.h"	
#include "stm32f4xx.h"

#define UART5_REC_LEN  			200  	//定义最大接收字节数 200
#define UART5_RECEIVE_BUF_LENGTH 896

extern char  UART5_RX_BUF[UART5_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16 UART5_RX_STA;         		//接收状态标记	
//如果想串口中断接收，请不要注释以下宏定义

extern u16 uart5_send_buf_length;
extern u8 uart5_send_buf[];
extern u16 uart5_rx_buf_length;
extern u8 uart5_rx_buf[];
extern u8 uart5_rx_irq_updata_user_reset_status;
extern u8 uart5_tx_irq_updata_user_reset_status;

void UART5_Init(int baudrate_index);
void UART5_DMA_Init(void);
void UART5_DataFrame_Send (unsigned char *send_buf,int length);
void u5_printf(char* fmt,...)  ;
#endif
#ifdef __cplusplus
}
#endif


