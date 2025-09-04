#include "hardwareserial.h"
#include "interrupt.h"
#include "sstream"
USART_TypeDef*  SERIAL_USART[SERIALn] = {STARBOT_SERIAL1};
GPIO_TypeDef*   SERIAL_PORT[SERIALn] = {STARBOT_SERIAL1_GPIO_PORT}; 
const uint32_t  SERIAL_USART_CLK[SERIALn] = {STARBOT_SERIAL1_CLK};
const uint32_t  SERIAL_PORT_CLK[SERIALn] = {STARBOT_SERIAL1_GPIO_CLK};
const uint16_t  SERIAL_TX_PIN[SERIALn] = {STARBOT_SERIAL1_TX_PIN}; 
const uint16_t  SERIAL_RX_PIN[SERIALn] = {STARBOT_SERIAL1_RX_PIN}; 
const uint16_t  SERIAL_IRQn[SERIALn] = {STARBOT_SERIAL1_IRQ};
const uint16_t  SERILA_NVIC[SERIALn] = {STARBOT_SERIAL1_NVIC};
         
HardwareSerial::HardwareSerial(Serial_TypeDef _Serial)
{
		Serial = _Serial;
		if(this->Serial == SERIAL1)
			Serial1 = this;
}
void HardwareSerial::begin(uint32_t baud)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef  NVIC_InitStructure;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //使能GPIOA时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);//使能USART1时钟
	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1); //GPIOA9复用为USART1
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1); //GPIOA10复用为USART1
	//USART_TX   
	GPIO_InitStructure.GPIO_Pin = SERIAL_TX_PIN[this->Serial]; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;								//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;						//速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; 							//推挽复用输出
	GPIO_Init(SERIAL_PORT[this->Serial], &GPIO_InitStructure);
	//USART_RX	 
	GPIO_InitStructure.GPIO_Pin = SERIAL_RX_PIN[this->Serial]; 
	GPIO_Init(SERIAL_PORT[this->Serial], &GPIO_InitStructure);
	
	USART_InitStructure.USART_BaudRate	 = baud;										//波特率设置				
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;	//字长为8位数据格式
	USART_InitStructure.USART_StopBits 	 = USART_StopBits_1;	//一个停止位
	USART_InitStructure.USART_Parity	 = USART_Parity_No;			//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
	
	USART_Init(SERIAL_USART[this->Serial], &USART_InitStructure); 											//初始化串口1

	NVIC_InitStructure.NVIC_IRQChannel =  SERIAL_IRQn[this->Serial]; 						//串口1中断通道      
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0; 
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;		
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			
	NVIC_Init(&NVIC_InitStructure);																//根据指定的参数初始化VIC寄存器、					   
	
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	
	USART_Cmd(SERIAL_USART[this->Serial], ENABLE);                                    //使能串口
}

uint32_t HardwareSerial::available(void)
{
	return (uint32_t)(SERIAL_BUFFER_SIZE + rx_buffer._iHead - rx_buffer._iTail) % SERIAL_BUFFER_SIZE ;
}
uint8_t HardwareSerial::read(void)
{
// if the head isn't ahead of the tail, we don't have any characters
  if ( rx_buffer._iHead == rx_buffer._iTail )
    return -1 ;

  uint8_t uc = rx_buffer._aucBuffer[rx_buffer._iTail] ;
  rx_buffer._iTail = (unsigned int)(rx_buffer._iTail + 1) % SERIAL_BUFFER_SIZE ;
  return uc ;

}

uint32_t HardwareSerial::write(uint8_t ch)
{
	USART_SendData(SERIAL_USART[this->Serial], ch);
	while(USART_GetFlagStatus(SERIAL_USART[this->Serial], USART_FLAG_TXE) == RESET); 
	return 1; 
}

void HardwareSerial::flush()
{
	rx_buffer._iTail = rx_buffer._iHead;
}

void HardwareSerial::print(const char *format, ...)
{
	va_list args;
	char buf[256];
	va_start (args, format);
	vsprintf (buf, format, args);       
	va_end (args);    
	putstr(buf);
}

void HardwareSerial::putstr(const char *str)
{
	int i;
	for(i = 0; i < strlen(str); i++){	
		write(str[i]);
	}
}
   
void HardwareSerial::irq()
{
	uint8_t data;
	if (USART_GetITStatus(SERIAL_USART[Serial], USART_IT_RXNE) != RESET)
	{
		data = USART_ReceiveData(SERIAL_USART[Serial]);
		rx_buffer.store_char(data); 
		USART_ClearITPendingBit(SERIAL_USART[Serial], USART_IT_RXNE);    
	}
}

