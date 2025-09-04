#ifdef __cplusplus
extern "C" {
#endif


#include "WS2812.h"
#define TIMING_ONE  61	// 0.8us电平时间 580ns~1us
#define TIMING_ZERO 28	// 0.3us电平时间 220ns~380ns
#define BuffLength  50*24
uint16_t dmaBuffer[BuffLength];
uint16_t dmaBuffer2[BuffLength];
uint16_t dmaBuffer3[BuffLength];
uint8_t ColorBuff[3]  = {0,0,0};
uint8_t ColorBuff2[3]  = {0,0,0};
uint8_t BlackColor[3] = {0,0,0};
void WS2812_Init_1(void)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;
	DMA_InitTypeDef DMA_InitStructure;

	RCC_AHB1PeriphClockCmd(STARBOT_WS2812_1_GPIO_CLK, ENABLE);	//使能PORTB时钟
	RCC_APB1PeriphClockCmd(STARBOT_WS2812_1_TIM_CLK, ENABLE);	//使能TIM3时钟
	RCC_AHB1PeriphClockCmd(STARBOT_WS2812_1_DMA_CLK, ENABLE);	//使能DMA时钟
	
	//初始化灯环RGB灯
	GPIO_InitStructure.GPIO_Pin = STARBOT_WS2812_1_PIN;				//PA6
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;			//复用功能
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;			//推挽输出
	GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;		//
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(STARBOT_WS2812_1_GPIO_PORT, &GPIO_InitStructure);
	
	GPIO_PinAFConfig(STARBOT_WS2812_1_GPIO_PORT, STARBOT_WS2812_1_PINSOU, STARBOT_WS2812_1_AF_TIM);	//配置PA6为定时器3复用
	
	TIM_TimeBaseStructure.TIM_Period = 119; //800KHz
	TIM_TimeBaseStructure.TIM_Prescaler = 0;
	TIM_TimeBaseStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(STARBOT_WS2812_1_TIM, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OC1Init(STARBOT_WS2812_1_TIM, &TIM_OCInitStructure);	 
	TIM_OC1PreloadConfig(STARBOT_WS2812_1_TIM, TIM_OCPreload_Enable);

	DMA_DeInit(STARBOT_WS2812_1_DMA_Stream);
	DMA_InitStructure.DMA_Channel = STARBOT_WS2812_1_DMA_CHANNEL;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)&STARBOT_WS2812_1_TIM->CCR1;
	DMA_InitStructure.DMA_Memory0BaseAddr = (u32)dmaBuffer;
    DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;
    DMA_InitStructure.DMA_BufferSize = 0;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;	

	DMA_Init(STARBOT_WS2812_1_DMA_Stream, &DMA_InitStructure);
	TIM_DMACmd(STARBOT_WS2812_1_TIM, STARBOT_WS2812_1_TIM_DMA_CC, ENABLE);//使能TIM3 CC1 DMA
}
void WS2812_Init_2(void)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;
	DMA_InitTypeDef DMA_InitStructure;

	RCC_AHB1PeriphClockCmd(STARBOT_WS2812_2_GPIO_CLK, ENABLE);	
	RCC_APB1PeriphClockCmd(STARBOT_WS2812_2_TIM_CLK, ENABLE);
	RCC_AHB1PeriphClockCmd(STARBOT_WS2812_2_DMA_CLK, ENABLE);
	
	//初始化灯环RGB灯
	GPIO_InitStructure.GPIO_Pin = STARBOT_WS2812_2_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(STARBOT_WS2812_2_GPIO_PORT, &GPIO_InitStructure);
	
	GPIO_PinAFConfig(STARBOT_WS2812_2_GPIO_PORT, STARBOT_WS2812_2_PINSOU, STARBOT_WS2812_2_AF_TIM);
	
	TIM_TimeBaseStructure.TIM_Period = 119; //800KHz
	TIM_TimeBaseStructure.TIM_Prescaler = 0;
	TIM_TimeBaseStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(STARBOT_WS2812_2_TIM, &TIM_TimeBaseStructure);

	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = 0;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OC1Init(STARBOT_WS2812_2_TIM, &TIM_OCInitStructure);	 
	TIM_OC1PreloadConfig(STARBOT_WS2812_2_TIM, TIM_OCPreload_Enable);

	DMA_DeInit(STARBOT_WS2812_2_DMA_Stream);
	DMA_InitStructure.DMA_Channel = STARBOT_WS2812_2_DMA_CHANNEL;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)&STARBOT_WS2812_2_TIM->CCR1;
	DMA_InitStructure.DMA_Memory0BaseAddr = (u32)dmaBuffer2;
    DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;
    DMA_InitStructure.DMA_BufferSize = 0;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;	

	DMA_Init(STARBOT_WS2812_2_DMA_Stream, &DMA_InitStructure);
	TIM_DMACmd(STARBOT_WS2812_2_TIM, STARBOT_WS2812_2_TIM_DMA_CC, ENABLE);//使能TIM3 CC1 DMA
}
static void GetColorPix(uint8_t *OutColorBuff,uint16_t Color)
{
	switch(Color)
	{
		case 1://红
			OutColorBuff[0] = 255;	//R
			OutColorBuff[1] = 0;	//G
			OutColorBuff[2] = 0;	//B
			break;
		case 2://绿
			OutColorBuff[0] = 0;	//R
			OutColorBuff[1] = 255;	//G
			OutColorBuff[2] = 0;	//B
			break;
		case 3://蓝
			OutColorBuff[0] = 0;	//R
			OutColorBuff[1] = 0;	//G
			OutColorBuff[2] = 255;	//B
		break;
		case 4://白
			OutColorBuff[0] = 255;	//R
			OutColorBuff[1] = 255;	//G
			OutColorBuff[2] = 255;	//B
		break;
		case 5://橙
			OutColorBuff[0] = 255;	//R
			OutColorBuff[1] = 153;	//G
			OutColorBuff[2] = 102;	//B
		break;
		case 6://黄
			OutColorBuff[0] = 255;	//R
			OutColorBuff[1] = 127;	//G
			OutColorBuff[2] = 0;	//B
		break;		
	}
}
static uint32_t changeL(uint8_t r,uint8_t g,uint8_t b, float light,uint8_t num)
{
	float h, s, v;
	uint8_t cmax, cmin, cdes;float k=0;
    uint32_t returnColor=0;
	float f, p, q, t;
	float rf, gf, bf;
	int i ;
	k=light/num;
	cmax = r > g ? r : g;
	if (b > cmax)
		cmax = b;
	cmin = r < g ? r : g;
	if (b < cmin)
		cmin = b;
	cdes = cmax - cmin;
	v = cmax / 255.0f;
	s = cmax == 0 ? 0 : cdes / (float) cmax;
	h = 0;
	if (cmax == r && g >= b)
		h = ((g - b) * 60.0f / cdes) + 0;
	else if (cmax == r && g < b)
		h = ((g - b) * 60.0f / cdes) + 360;
	else if (cmax == g)
		h = ((b - r) * 60.0f / cdes) + 120;
	else
		h = ((r - g) * 60.0f / cdes) + 240;
	//////
	v *= k;
	i = ((int) (h / 60) % 6);
	f = (h / 60) - i;
	p = v * (1 - s);
	q = v * (1 - f * s);
	t = v * (1 - (1 - f) * s);
	switch (i) 
	{
		case 0:
			rf = v;
			gf = t;
			bf = p;
			break;
		case 1:
			rf = q;
			gf = v;
			bf = p;
			break;
		case 2:
			rf = p;
			gf = v;
			bf = t;
			break;
		case 3:
			rf = p;
			gf = q;
			bf = v;
			break;
		case 4:
			rf = t;
			gf = p;
			bf = v;
			break;
		case 5:
			rf = v;
			gf = p;
			bf = q;
			break;
		default:
			break;
	}
	r = (uint8_t) (rf * 255.0);
	g = (uint8_t) (gf * 255.0);
	b = (uint8_t) (bf * 255.0);
	returnColor = ((uint32_t) r << 16) | ((uint32_t) g << 8) | b;
	return returnColor;
}
//呼吸功能函数
static void WS2812_Breathing(uint8_t *color, uint16_t len)
{
    uint8_t i;
	uint16_t buffersize = 0;
    buffersize = (len * 24) +1;       // number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes
	int memaddr = 0;
	uint16_t result_len=0;
	result_len = len;
    while(result_len)
    {
        /*  green data */
        for(i = 0; i < 8; i++)
        {
            dmaBuffer[memaddr] = ((color[1] << i) & 0x0080) ? TIMING_ONE : TIMING_ZERO;
			memaddr++;
        }
        /*  red data */
        for(i = 0; i < 8; i++)
        {   
            dmaBuffer[memaddr] = ((color[0] << i) & 0x0080) ? TIMING_ONE : TIMING_ZERO;
			memaddr++;
        }

        /*  blue data */
        for(i = 0; i < 8; i++)
        {
            dmaBuffer[memaddr] = ((color[2] << i) & 0x0080) ? TIMING_ONE : TIMING_ZERO;
			memaddr++;
        }
        result_len--;
    }
    DMA_SetCurrDataCounter(STARBOT_WS2812_1_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_1_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_1_TIM, STARBOT_WS2812_1_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_1_TIM, DISABLE);
}
//呼吸功能函数
static void WS2812_Breathing2(uint8_t *color, uint16_t len)
{
    uint8_t i;
	uint16_t buffersize = 0;
    buffersize = (len * 24) +1;       // number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes
	int memaddr = 0;
	uint16_t result_len=0;
	result_len = len;
    while(result_len)
    {
        /*  green data */
        for(i = 0; i < 8; i++)
        {
            dmaBuffer2[memaddr] = ((color[1] << i) & 0x0080) ? TIMING_ONE : TIMING_ZERO;
			memaddr++;
        }
        /*  red data */
        for(i = 0; i < 8; i++)
        {   
            dmaBuffer2[memaddr] = ((color[0] << i) & 0x0080) ? TIMING_ONE : TIMING_ZERO;
			memaddr++;
        }

        /*  blue data */
        for(i = 0; i < 8; i++)
        {
            dmaBuffer2[memaddr] = ((color[2] << i) & 0x0080) ? TIMING_ONE : TIMING_ZERO;
			memaddr++;
        }
        result_len--;
    }
    DMA_SetCurrDataCounter(STARBOT_WS2812_2_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_2_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_2_TIM, STARBOT_WS2812_2_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_2_TIM, DISABLE);
}
//顺时针逐个亮流水功能函数
static void WS2812_FluxionPositive(uint8_t *color, uint16_t len,uint16_t dif)
{
	int i,j;
	uint16_t memaddr2 = 0;
	uint16_t buffersize;	
	uint16_t Flowing_num=0;
	uint16_t result_len=0;
	buffersize = (len*24)+1;	// number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes
	result_len=dif;
	while (result_len)
	{	
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer[memaddr2] = ((color[1]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer[memaddr2] = ((color[0]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer[memaddr2] = ((color[2]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		result_len--;
	}
	//当前灯灭的位置
	Flowing_num=len-dif;
	for(j=0;j<Flowing_num;j++)
	{  
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
	}
    DMA_SetCurrDataCounter(STARBOT_WS2812_1_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_1_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_1_TIM, STARBOT_WS2812_1_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_1_TIM, DISABLE);
}
//顺时针逐个亮流水功能函数
static void WS2812_FluxionPositive2(uint8_t *color, uint16_t len,uint16_t dif)
{
	int i,j;
	uint16_t memaddr2 = 0;
	uint16_t buffersize;	
	uint16_t Flowing_num=0;
	uint16_t result_len=0;
	buffersize = (len*24)+1;	// number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes
	result_len=dif;
	while (result_len)
	{	
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer2[memaddr2] = ((color[1]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer2[memaddr2] = ((color[0]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer2[memaddr2] = ((color[2]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		result_len--;
	}
	//当前灯灭的位置
	Flowing_num=len-dif;
	for(j=0;j<Flowing_num;j++)
	{  
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer2[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer2[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer2[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
	}
    DMA_SetCurrDataCounter(STARBOT_WS2812_2_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_2_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_2_TIM, STARBOT_WS2812_2_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_2_TIM, DISABLE);
}
//逆时针逐个亮流水功能函数
static void WS2812_FluxionReverse(uint8_t *color, uint16_t len,uint16_t dif)
{
	int i,j;
	uint16_t memaddr2 = 0;
	uint16_t buffersize;	
	uint16_t Flowing_num=0;
	uint16_t result_len=0;
	buffersize = (len*24)+1;	// number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes
	//当前灯灭的位置
	for(j=0;j<dif;j++)
	{  
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
	}
	result_len=len-dif;
	while (result_len)
	{	
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer[memaddr2] = ((color[1]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer[memaddr2] = ((color[0]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer[memaddr2] = ((color[2]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		result_len--;
	}
    DMA_SetCurrDataCounter(STARBOT_WS2812_1_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_1_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_1_TIM, STARBOT_WS2812_1_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_1_TIM, DISABLE);
}
//逆时针逐个亮流水功能函数
static void WS2812_FluxionReverse2(uint8_t *color, uint16_t len,uint16_t dif)
{
	int i,j;
	uint16_t memaddr2 = 0;
	uint16_t buffersize;	
	uint16_t Flowing_num=0;
	uint16_t result_len=0;
	buffersize = (len*24)+1;	// number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes
	//当前灯灭的位置
	for(j=0;j<dif;j++)
	{  
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer2[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer2[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer2[memaddr2] = TIMING_ZERO;
			memaddr2++;
		}
	}
	result_len=len-dif;
	while (result_len)
	{	
		for(i=0; i<8; i++) // RED
		{
			dmaBuffer2[memaddr2] = ((color[1]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // BLUE
		{
			dmaBuffer2[memaddr2] = ((color[0]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		for(i=0; i<8; i++) // GREEN data
		{
			dmaBuffer2[memaddr2] = ((color[2]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
			memaddr2++;
		}
		result_len--;
	}
    DMA_SetCurrDataCounter(STARBOT_WS2812_2_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_2_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_2_TIM, STARBOT_WS2812_2_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_2_TIM, DISABLE);
}
//单个灯流水功能函数
static void WS2812_OneLenFluxion(uint8_t *color, uint16_t len,uint16_t NowPoint)
{
	int i;
	uint16_t memaddr2 = 0;
	uint16_t buffersize;	
	uint16_t Flowing_num=0;
	uint16_t result_len=0;
	buffersize = (len*24)+1;	// number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes

	//result_len=len;
	for(result_len = 0;result_len<len;result_len++)
	{	
		if(result_len == NowPoint)
		{
			for(i=0; i<8; i++) // RED
			{
				dmaBuffer[memaddr2] = ((color[1]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // BLUE
			{
				dmaBuffer[memaddr2] = ((color[0]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // GREEN data
			{
				dmaBuffer[memaddr2] = ((color[2]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
				memaddr2++;
			}		
		}
		//当前灯灭的位置
		else
		{
			for(i=0; i<8; i++) // GREEN data
			{
				dmaBuffer[memaddr2] = TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // RED
			{
				dmaBuffer[memaddr2] = TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // BLUE
			{
				dmaBuffer[memaddr2] = TIMING_ZERO;
				memaddr2++;
			}
		}	
	}
    DMA_SetCurrDataCounter(STARBOT_WS2812_1_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_1_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_1_TIM, STARBOT_WS2812_1_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_1_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_1_DMA_Stream, STARBOT_WS2812_1_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_1_TIM, DISABLE);
}
//单个灯流水功能函数
static void WS2812_OneLenFluxion2(uint8_t *color, uint16_t len,uint16_t NowPoint)
{
	int i;
	uint16_t memaddr2 = 0;
	uint16_t buffersize;	
	uint16_t Flowing_num=0;
	uint16_t result_len=0;
	buffersize = (len*24)+1;	// number of bytes needed is #LEDs * 24 bytes + 42 trailing bytes

	//result_len=len;
	for(result_len = 0;result_len<len;result_len++)
	{	
		if(result_len == NowPoint)
		{
			for(i=0; i<8; i++) // RED
			{
				dmaBuffer2[memaddr2] = ((color[1]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // BLUE
			{
				dmaBuffer2[memaddr2] = ((color[0]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // GREEN data
			{
				dmaBuffer2[memaddr2] = ((color[2]<<i) & 0x0080) ? TIMING_ONE:TIMING_ZERO;
				memaddr2++;
			}		
		}
		//当前灯灭的位置
		else
		{
			for(i=0; i<8; i++) // GREEN data
			{
				dmaBuffer2[memaddr2] = TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // RED
			{
				dmaBuffer2[memaddr2] = TIMING_ZERO;
				memaddr2++;
			}
			for(i=0; i<8; i++) // BLUE
			{
				dmaBuffer2[memaddr2] = TIMING_ZERO;
				memaddr2++;
			}
		}	
	}
    DMA_SetCurrDataCounter(STARBOT_WS2812_2_DMA_Stream, buffersize);
    TIM_Cmd(STARBOT_WS2812_2_TIM, ENABLE);
    TIM_DMACmd(STARBOT_WS2812_2_TIM, STARBOT_WS2812_2_TIM_DMA_CC, ENABLE);
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, ENABLE);
    while(!DMA_GetFlagStatus(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF));
    DMA_Cmd(STARBOT_WS2812_2_DMA_Stream, DISABLE);
    DMA_ClearFlag(STARBOT_WS2812_2_DMA_Stream, STARBOT_WS2812_2_DMA_TCIF);
    TIM_Cmd(STARBOT_WS2812_2_TIM, DISABLE);
}
//顺时针逐个亮流水
static void PositiveWaterfallMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{ 
	u16 i;
	if(LedType == 1)
	{
		for(i=0;i<LenNum+1;i++)
		{
			WS2812_FluxionPositive(color,LenNum,i);	
			delay(delay_data-LenNum*2);			
		}
		WS2812_Breathing(BlackColor,LenNum);
		delay(100);	
	}
	if(LedType == 2)
	{
		for(i=0;i<LenNum+1;i++)
		{
			WS2812_FluxionPositive2(color,LenNum,i);	
			delay(delay_data-LenNum*2);			
		}
		WS2812_Breathing2(BlackColor,LenNum);
		delay(100);		
	}

}
//逆时针逐个灯亮流水
static void ReverseWaterfallMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{	
	int i;
	if(LedType == 1)
	{
		for(i=LenNum;i>=0;i--)
		{
			WS2812_FluxionReverse(color,LenNum,i);	
			delay(delay_data);			
		}
		WS2812_Breathing(BlackColor,LenNum);
		delay(500);	
	}
	if(LedType == 2)
	{
		for(i=LenNum;i>=0;i--)
		{
			WS2812_FluxionReverse2(color,LenNum,i);	
			delay(delay_data);			
		}
		WS2812_Breathing2(BlackColor,LenNum);
		delay(500);	
	}
	
}
//来回逐个灯亮流水
static void ReciprocatingWaterfallMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{ 
	u16 i;
	if(LedType == 1)
	{
		for(i=0;i<LenNum+1;i++)
		{
			WS2812_FluxionPositive(color,LenNum,i);	
			delay(delay_data);			
		}
		for(i=LenNum;i>=0;i--)
		{
			WS2812_FluxionReverse(color,LenNum,i);	
			delay(delay_data);			
		}
		WS2812_Breathing(BlackColor,LenNum);
		delay(500);	
	}
	if(LedType == 2)
	{
		for(i=0;i<LenNum+1;i++)
		{
			WS2812_FluxionPositive2(color,LenNum,i);	
			delay(delay_data);			
		}
		for(i=LenNum;i>=0;i--)
		{
			WS2812_FluxionReverse2(color,LenNum,i);	
			delay(delay_data);			
		}
		WS2812_Breathing2(BlackColor,LenNum);
		delay(500);	
	}
	
}
//顺时针单个灯亮流水
static void PositiveWaterfallOneMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{
	int i;
	if(LedType == 1)
	{
		for(i=0;i<LenNum+1;i++)
		{
			WS2812_OneLenFluxion(color,LenNum,i);
			delay(delay_data);
		}		
	}
	if(LedType == 2)
	{
		for(i=0;i<LenNum+1;i++)
		{
			WS2812_OneLenFluxion2(color,LenNum,i);
			delay(delay_data);
		}		
	}

}
//逆时针单个灯亮流水
static void ReversePositiveWaterfallOneMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{
	int i;
	if(LedType == 1)
	{
		for(i=LenNum;i>=0;i--)
		{
			WS2812_OneLenFluxion(color,LenNum,i);
			delay(delay_data);
		}	
	}
	if(LedType == 2)
	{
		for(i=LenNum;i>=0;i--)
		{
			WS2812_OneLenFluxion(color,LenNum,i);
			delay(delay_data);
		}	
	}
	
}
//来回单个灯亮流水
static void ReciprocatingWaterfallOneMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{
	int i;
	if(LedType == 1)
	{
		for(i=0;i<LenNum;i++)
		{
			WS2812_OneLenFluxion(color,LenNum,i);
			delay(delay_data);
		}
		for(i=LenNum;i>=0;i--)
		{
			WS2812_OneLenFluxion(color,LenNum,i);
			delay(delay_data);
		}		
	}
	if(LedType == 2)
	{
		for(i=0;i<LenNum;i++)
		{
			WS2812_OneLenFluxion2(color,LenNum,i);
			delay(delay_data);
		}
		for(i=LenNum;i>=0;i--)
		{
			WS2812_OneLenFluxion2(color,LenNum,i);
			delay(delay_data);
		}		
	}	

}
//**呼吸用这个
static void BrightnessMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{   
	u16 i;
	uint8_t rgbRed[3] = {0,0,0};
	uint32_t tmp_brightness=0;
	uint8_t rgbRed2[3] = {0,0,0};
	uint32_t tmp_brightness2=0;
	if(LedType == 1)
	{
		for(i=0;i<50;i++)
		{ 
			tmp_brightness = changeL(color[0] ,color[1] ,color[2], i,50);
			rgbRed[0]= (tmp_brightness & 0x00ff0000)>>16;
			rgbRed[1]= (tmp_brightness & 0x00ff00)>>8;
			rgbRed[2]= tmp_brightness & 0x000000ff;
			WS2812_Breathing(rgbRed,LenNum);
			delay(delay_data);	
		}
		for(i=50;i>0;i--)
		{ 
			tmp_brightness=changeL(color[0] ,color[1] ,color[2], i,50);
			rgbRed[0]=(tmp_brightness & 0x00ff0000)>>16;
			rgbRed[1]=(tmp_brightness & 0x00ff00)>>8;
			rgbRed[2]=tmp_brightness & 0x000000ff;
			WS2812_Breathing(rgbRed,LenNum);
			delay(delay_data);	
		}	
	}
	if(LedType == 2)
	{
		for(i=0;i<50;i++)
		{ 
			tmp_brightness2 = changeL(color[0] ,color[1] ,color[2], i,50);
			rgbRed2[0]= (tmp_brightness2 & 0x00ff0000)>>16;
			rgbRed2[1]= (tmp_brightness2 & 0x00ff00)>>8;
			rgbRed2[2]= tmp_brightness2 & 0x000000ff;
			WS2812_Breathing(rgbRed2,LenNum);
			delay(delay_data);	
		}
		for(i=50;i>0;i--)
		{ 
			tmp_brightness2 = changeL(color[0] ,color[1] ,color[2], i,50);
			rgbRed2[0]=(tmp_brightness2 & 0x00ff0000)>>16;
			rgbRed2[1]=(tmp_brightness2 & 0x00ff00)>>8;
			rgbRed2[2]=tmp_brightness2 & 0x000000ff;
			WS2812_Breathing(rgbRed2,LenNum);
			delay(delay_data);	
		}	
	}	
	
}
//**亮灭模式
static void BrightOutMode(uint8_t LedType,uint8_t *color,uint16_t LenNum,uint16_t delay_data)
{   
	if(LedType == 1)
	{
		WS2812_Breathing(color,LenNum);
		delay(delay_data);	
		WS2812_Breathing(BlackColor,LenNum);
		delay(delay_data);	
	}
	if(LedType == 2)
	{
		WS2812_Breathing2(color,LenNum);
		delay(delay_data);	
		WS2812_Breathing2(BlackColor,LenNum);
		delay(delay_data);	
	}

}
//开启某个颜色
static void OnLedColorMode(uint8_t LedType,uint8_t *color,uint16_t LenNum)
{	
	if(LedType == 1)
	{
		WS2812_Breathing(color,LenNum);		
	}
	if(LedType == 2)
	{
		WS2812_Breathing2(color,LenNum);		
	}
}
//关闭显示颜色
static void OffLedColorMode(uint8_t LedType,uint16_t LenNum)
{
	if(LedType == 1)
	{
		WS2812_Breathing(BlackColor,LenNum);		
	}
	if(LedType == 2)
	{
		WS2812_Breathing2(BlackColor,LenNum);		
	}	
}
//WS2812功能函数调用
///函数名称：OperatingFun
///输入参数：InputColor->颜色
//1->红 2->绿 3->蓝 4->白 5->橙 6->黄
///输入参数：LenNum->LED灯个数
///输入参数：delay_data->延时时间
///输入参数：MainMode->模式
//1->关闭显示 2->某个颜色常亮 3->某个颜色亮灭 4->某个颜色顺时针逐个亮流水 5->某个颜色逆时针逐个亮流水
//6->某个颜色来回逐个亮流水 7->某个颜色顺时针单个亮流水 8->某个颜色逆时针单个亮流水 
//9->某个颜色来回单个亮流水10->某个颜色呼吸
void OperatingFun(WS2812_TypeDef ledType,uint16_t InputColor,uint16_t LenNum,uint16_t delay_data,uint16_t MainMode)
{	
	if(ledType == WS2812_1)
	{
		GetColorPix(ColorBuff,InputColor);
		switch(MainMode)
		{
			case 1: //关闭显示
				OffLedColorMode(1,LenNum);
				break;
			case 2://开启某个颜色
				OnLedColorMode(1,ColorBuff,LenNum);
				break;
			case 3://亮灭
				BrightOutMode(1,ColorBuff,LenNum,delay_data);
				break;
			case 4://顺时针逐个亮流水
				PositiveWaterfallMode(1,ColorBuff,LenNum,delay_data);
				break;
			case 5://逆时针逐个亮流水
				ReverseWaterfallMode(1,ColorBuff,LenNum,delay_data);
				break;
			case 6://来回逐个亮流水
				ReciprocatingWaterfallMode(1,ColorBuff,LenNum,delay_data);
				break;
			case 7://顺时针单个亮流水
				PositiveWaterfallOneMode(1,ColorBuff,LenNum,delay_data);
				break;
			case 8://逆时针单个亮流水
				ReversePositiveWaterfallOneMode(1,ColorBuff,LenNum,delay_data);
				break;
			case 9://来回单个亮流水
				ReciprocatingWaterfallOneMode(1,ColorBuff,LenNum,delay_data);
				break;
			case 10://呼吸
				BrightnessMode(1,ColorBuff,LenNum,delay_data);
				break;
		}	
	}
	if(ledType == WS2812_2)
	{
		GetColorPix(ColorBuff2,InputColor);
		switch(MainMode)
		{
			case 1: //关闭显示
				OffLedColorMode(2,LenNum);
				break;
			case 2://开启某个颜色
				OnLedColorMode(2,ColorBuff2,LenNum);
				break;
			case 3://亮灭
				BrightOutMode(2,ColorBuff2,LenNum,delay_data);
				break;
			case 4://顺时针逐个亮流水
				PositiveWaterfallMode(2,ColorBuff2,LenNum,delay_data);
				break;
			case 5://逆时针逐个亮流水
				ReverseWaterfallMode(2,ColorBuff2,LenNum,delay_data);
				break;
			case 6://来回逐个亮流水
				ReciprocatingWaterfallMode(2,ColorBuff2,LenNum,delay_data);
				break;
			case 7://顺时针单个亮流水
				PositiveWaterfallOneMode(2,ColorBuff2,LenNum,delay_data);
				break;
			case 8://逆时针单个亮流水
				ReversePositiveWaterfallOneMode(2,ColorBuff2,LenNum,delay_data);
				break;
			case 9://来回单个亮流水
				ReciprocatingWaterfallOneMode(2,ColorBuff2,LenNum,delay_data);
				break;
			case 10://呼吸
				BrightnessMode(2,ColorBuff2,LenNum,delay_data);
				break;
		}	
	}
}
	

#ifdef __cplusplus
}
#endif

