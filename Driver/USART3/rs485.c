#ifdef __cplusplus
extern "C" {
#endif

#include "rs485.h"
#include "usart3.h"
	
//接收到的数据长度
u8 RS485_RX_CNT=0;
u8 RS485_send_buf[1024]; 	
void RS485_Init(u32 bound)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); 	//使能GPIOC时钟
	//PC7推挽输出，485模式控制  
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7; 				//GPIOC7
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;			//输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;		//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; 			//推挽输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; 			//上拉
	GPIO_Init(GPIOC,&GPIO_InitStructure); 					//初始化PG8
	GPIO_ResetBits(GPIOC,GPIO_Pin_7);						//默认接收模式		
	USART3_Init(bound);
}	
//RS485发送len个字节.
//buf:发送区首地址
//len:发送的字节数(为了和本代码的接收匹配,这里建议不要超过64个字节)	
void RS485_Send_Data(u8 *buf,u8 len)
{
	u8 t;
	RS485_TxRx_EN(1);			//设置为发送模式
	USART3_DataFrame_Send(buf,len);	 	
	RS485_RX_CNT=0;	  
	RS485_TxRx_EN(0);			//设置为接收模式	
}
//RS485查询接收到的数据
//buf:接收缓存首地址
//len:读到的数据长度
void RS485_Receive_Data(u8 *buf,u8 *len)
{
	u8 rxlen=RS485_RX_CNT;
	//GetReceiveLength();
	u8 i=0;
	*len=0;				//默认为0
	//delay_ms(10);		//等待10ms,连续超过10ms没有接收到一个数据,则认为接收结束
	
}	
void RS485_TxRx_EN(u8 TxRx_En)
{   
	if(0 == TxRx_En)
		GPIO_ResetBits(GPIOC,GPIO_Pin_7);	//接收模式
	if(1 == TxRx_En)
		GPIO_SetBits(GPIOC,GPIO_Pin_7);		//发送模式
}
//RS485,printf 函数
//确保一次发送数据不超过USART3_MAX_SEND_LEN字节
void RS485_printf(char* fmt,...)  
{  
	u16 i; 
	va_list ap; 
	va_start(ap,fmt);
	vsprintf((char*)RS485_send_buf,fmt,ap);
	va_end(ap);
	i=strlen((const char*)RS485_send_buf);		//此次发送数据的长度
	RS485_TxRx_EN(1);			//设置为发送模式
	USART3_DataFrame_Send(RS485_send_buf,i); 
//	RS485_TxRx_EN(0);			//设置为接收模式
}	
#ifdef __cplusplus
}
#endif	