#ifdef __cplusplus
extern "C" {
#endif

#include "usart2.h"		    
#include <stdarg.h>
#include "string.h"

u16 usart2_send_buf_length = 0;
u8 usart2_send_buf[USART2_RECEIVE_BUF_LENGTH];
u16 usart2_rx_buf_length = 0;
u8 usart2_rx_buf[USART2_RECEIVE_BUF_LENGTH];

/*
 * 函数名：USART2_Init
 * 描述  ：串口3初始化函数
 * 输入  ：波特率
 * 输出  ：无
 */
void USART2_Init(int baudrate)
{
	//GPIO端口设置
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE); //使能GPIOD时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);//使能USART2时钟，注意串口3的时钟是挂在APB1上的
	
	//USART2端口配置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_6; //GPIOA9与GPIOA10
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
	GPIO_Init(GPIOD,&GPIO_InitStructure); 
		//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource5,GPIO_AF_USART2); 
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource6,GPIO_AF_USART2); 

   //USART1 初始化设置
	USART_InitStructure.USART_BaudRate = baudrate;//波特率设置
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
	USART_Init(USART2, &USART_InitStructure); 
	USART_Cmd(USART2, ENABLE); 
	
	USART_ITConfig(USART2, USART_IT_IDLE, ENABLE);//开启USART空闲中断
	
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;//串口2中断通道  
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//抢占优先级3  
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;       //子优先级3  
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;         //IRQ通道使能  
	NVIC_Init(&NVIC_InitStructure); //根据指定的参数初始化VIC寄存器
		
	USART2_DMA_Init();
}


void USART2_DMA_Init(void)
{
	DMA_InitTypeDef  DMA_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1,ENABLE);//DMA1时钟使能 

	USART_DMACmd(USART2,USART_DMAReq_Tx,ENABLE);  //使能串口3的DMA发送     
	USART_DMACmd(USART2,USART_DMAReq_Rx,ENABLE);  //使能串口3的DMA接收
	//****************************配置USART2发送  TX
	DMA_DeInit(DMA1_Stream6);                         											//DMA数据流
	while (DMA_GetCmdStatus(DMA1_Stream6) != DISABLE);											//等待DMA可配置   
	// 配置 DMA Stream   
	DMA_InitStructure.DMA_Channel = DMA_Channel_4;  												//通道选择  
	DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)&USART2->DR;						//DMA外设地址  
	DMA_InitStructure.DMA_Memory0BaseAddr = (u32)usart2_send_buf;						//DMA 存储器0地址  
	DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;									//存储器到外设模式  
	DMA_InitStructure.DMA_BufferSize = usart2_send_buf_length;							//数据传输量   
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				//外设非增量模式  
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;									//存储器增量模式  
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;	//外设数据长度:8位  
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;					//存储器数据长度:8位  
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;														//使用普通模式   
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;										//中等优先级  
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;           
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;  
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;							//存储器突发单次传输  
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;			//外设突发单次传输  
	DMA_Init(DMA1_Stream6, &DMA_InitStructure);															//初始化DMA Stream  
	//DMA NVIC    
	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Stream6_IRQn;    
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;    
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;    
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;    
	NVIC_Init(&NVIC_InitStructure);    
	DMA_ITConfig(DMA1_Stream6,DMA_IT_TC,ENABLE);  
	//****************************配置UART1接收                            //RX 
	DMA_DeInit(DMA1_Stream5);  
	while (DMA_GetCmdStatus(DMA1_Stream5) != DISABLE);											//等待DMA可配置   
	DMA_InitStructure.DMA_Channel = DMA_Channel_4;  												//通道选择  
	DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)&USART2->DR;						//DMA外设地址  
	DMA_InitStructure.DMA_Memory0BaseAddr = (u32)usart2_rx_buf;							//DMA 存储器0地址  
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory ;								//外设到存储器模式  
	DMA_InitStructure.DMA_BufferSize = USART2_RECEIVE_BUF_LENGTH;						//数据传输量   
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				//外设非增量模式  
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;									//存储器增量模式  
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;	//外设数据长度:8位  
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;					//存储器数据长度:8位  
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;														//使用普通模式   
	DMA_InitStructure.DMA_Priority = DMA_Priority_High;											//中等优先级  
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;           
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;  
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;							//存储器突发单次传输  
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;			//外设突发单次传输  
	DMA_Init(DMA1_Stream5, &DMA_InitStructure);															//初始化DMA Stream  
	DMA_Cmd(DMA1_Stream5, ENABLE); 																					//开启DMA传输

	usart2_rx_irq_updata_user_reset_status = 0;
	usart2_tx_irq_updata_user_reset_status = 0;
}

u8 usart2_tx_irq_updata_user_reset_status = 0;
//发送TX
void DMA1_Stream6_IRQHandler(void)
{
    if(DMA_GetITStatus(DMA1_Stream6,DMA_IT_TCIF6) != RESET)
		{
        DMA_Cmd(DMA1_Stream6,DISABLE); //DISABLE DMA 
				DMA_ClearFlag(DMA1_Stream6,DMA_FLAG_TCIF6); 
				usart2_tx_irq_updata_user_reset_status = 0;
    }
}
/*
 * Function Name:USART1_DataFrame_Send
 * Description	:
 * Input  			:send_buf, send_buf length
 * Output  			:None
 */ 
void USART2_DataFrame_Send(unsigned char *send_buf,int length)
{
	if(usart2_tx_irq_updata_user_reset_status == 0)
	{
		memcpy(&usart2_send_buf,send_buf,length);
		DMA_SetCurrDataCounter(DMA1_Stream6,length);//设置传输数据长度
		DMA_Cmd(DMA1_Stream6,ENABLE); //启动DMA
		USART_DMACmd(USART2, USART_DMAReq_Tx, ENABLE);
		usart2_tx_irq_updata_user_reset_status = 1;
	}
}
u8 usart2_rx_irq_updata_user_reset_status = 0;
//接收RX
void USART2_IRQHandler(void)
{    
    if(USART_GetITStatus(USART2,USART_IT_IDLE) != RESET)
    {
		DMA_Cmd(DMA1_Stream5, DISABLE); 
		USART2->SR;
		USART2->DR;
		DMA_ClearFlag(DMA1_Stream5,DMA_FLAG_TCIF5 | DMA_FLAG_FEIF5 | DMA_FLAG_DMEIF5 |
		DMA_FLAG_TEIF5 | DMA_FLAG_HTIF5);//清除DMA2_Steam7传输完成标志  
		DMA_SetCurrDataCounter(DMA1_Stream5, USART2_RECEIVE_BUF_LENGTH);  
		DMA_Cmd(DMA1_Stream5, ENABLE);    
		usart2_rx_irq_updata_user_reset_status = 1;		
    }
}
//串口3,printf 函数
//确保一次发送数据不超过USART2_MAX_SEND_LEN字节
void u2_printf(char* fmt,...)  
{  
	u16 i; 
	va_list ap; 
	va_start(ap,fmt);
	vsprintf((char*)usart2_send_buf,fmt,ap);
	va_end(ap);
	i=strlen((const char*)usart2_send_buf);		//此次发送数据的长度
	USART2_DataFrame_Send(usart2_send_buf,i); 
}	

#ifdef __cplusplus
}
#endif

