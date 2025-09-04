#include "adc.h"
GPIO_TypeDef* ADC_PORT[ADCRn] = {STARBOT_ADC1_GPIO_PORT, STARBOT_ADC2_GPIO_PORT};
const uint16_t  ADC_PIN[ADCRn] = {STARBOT_ADC1_PIN, STARBOT_ADC2_PIN};
const uint32_t  ADC_PORT_CLK[ADCRn] = {STARBOT_ADC1_GPIO_CLK, STARBOT_ADC2_GPIO_CLK};
const uint16_t  ADC_CHANNEL[ADCRn] = {STARBOT_ADC1_CHANNEL, STARBOT_ADC2_CHANNEL};
M_ADC::M_ADC()
{

}
void M_ADC::update(float _threshold, float _volt_min, float _volt_max,M_ADC_TypeDef _adc)
{ 
	threshold = _threshold;
	volt_min = _volt_min;
	volt_max = _volt_max;
	adc = _adc  ;
	battery_s =(( _volt_max - _volt_min)/2.0 + _volt_min);
}
void M_ADC::init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	DMA_InitTypeDef DMA_InitStructure;
	ADC_InitTypeDef ADC_InitStructure;
	ADC_CommonInitTypeDef ADC_CommonInitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	GPIO_InitStructure.GPIO_Pin     = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;  //不带上下拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
	GPIO_InitStructure.GPIO_Pin     = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;  //不带上下拉
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
 	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);											//DMA2时钟使能 
	DMA_DeInit(DMA2_Stream0);                         											//DMA数据流
	while (DMA_GetCmdStatus(DMA2_Stream0) != DISABLE);											//等待DMA可配置   
	DMA_InitStructure.DMA_Channel = DMA_Channel_0;  											  //通道选择  
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)ADC1_DR_ADDRESS;						//DMA外设地址  
	DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)&ADC_ConvertedValue;						//DMA 存储器0地址  
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;									    //传输方向为从外设到内存  
	DMA_InitStructure.DMA_BufferSize = 2;														//数据传输量   
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				    		//外设非增量模式  
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;										//存储器增量模式  
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;					//外设数据大小为半字，即两个字节   
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;							//存储器大小也为半字 
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;												//循环传输模式 
	DMA_InitStructure.DMA_Priority = DMA_Priority_High;										  	//高优先级  
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Enable;//DMA_FIFOMode_Disable;                                      //不使用FIFO
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;                           //FIFO阈值
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;                                 //存储器突发单次传输
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;                         //外设突发单次传输
	DMA_Init(DMA2_Stream0, &DMA_InitStructure);													//初始化DMA Stream  
	DMA_Cmd(DMA2_Stream0, ENABLE); 
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);                      //ADC1时钟使能
	ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;									//独立模式
	ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;									//预分频4分频。ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz 
	ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_20Cycles;//两个采样阶段之间的延迟20个时钟周期
	ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled; 		 //DMA失能
	ADC_CommonInit(&ADC_CommonInitStructure);													           //初始化

	ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b; 									    //12位转换精度 
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;                                //扫描模式用于多通道转换
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;                          //连续转换
	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None; //不用外部触发
	ADC_InitStructure.ADC_ExternalTrigConv =  0;//即使不用也要初始化一下，免得内存自动带入错误的值，导致不必要的错误
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;                      //数据右对齐      
	ADC_InitStructure.ADC_NbrOfConversion = 2;                                  //转换通道数  
	ADC_Init(ADC1, &ADC_InitStructure);
	
	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE); //控制DMA传输一组数据后发不发送DMA请求，与ADC转换后发送DMA请求无关   
  ADC_DMACmd(ADC1, ENABLE);  
	ADC_Cmd(ADC1, ENABLE);
	
	                            	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_2,1, ADC_SampleTime_480Cycles);  	 //设置转换通道的顺序
  ADC_RegularChannelConfig(ADC1, ADC_Channel_10,2, ADC_SampleTime_480Cycles);  	 //设置转换通道的顺序 	
//	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);                              //控制DMA传输一组数据后发不发送DMA请求，与ADC转换后发送DMA请求无关  
//	ADC_Cmd(ADC1, ENABLE);    
	ADC_SoftwareStartConv(ADC1); 
                                                               //使用软件触发
/*																															 
//	ADC_DMACmd(ADC1, ENABLE); 
//  while(ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC)==RESET);//等待转换完毕
//	GPIO_InitTypeDef GPIO_InitStructure;
//	DMA_InitTypeDef DMA_InitStructure;
//	ADC_InitTypeDef ADC_InitStructure;
//	ADC_CommonInitTypeDef ADC_CommonInitStructure;

//	RCC_AHB1PeriphClockCmd(ADC_PORT_CLK[this->adc], ENABLE);
//	GPIO_InitStructure.GPIO_Pin     = ADC_PIN[this->adc];
//	GPIO_InitStructure.GPIO_Mode    = GPIO_Mode_AIN;
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;  //不带上下拉
//	GPIO_Init(ADC_PORT[this->adc], &GPIO_InitStructure);
//	
// 	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);											//DMA1时钟使能 
//	DMA_DeInit(DMA2_Stream0);                         											//DMA数据流
//	while (DMA_GetCmdStatus(DMA2_Stream0) != DISABLE);											//等待DMA可配置   
//	DMA_InitStructure.DMA_Channel = DMA_Channel_0;  											//通道选择  
//	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)ADC1_DR_ADDRESS;						//DMA外设地址  
//	DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)&ADC_ConvertedValue;						//DMA 存储器0地址  
//	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;									    //传输方向为从外设到内存  
//	DMA_InitStructure.DMA_BufferSize = 2;														//数据传输量   
//	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;				    		//外设非增量模式  
//	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;										//存储器增量模式  
//	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;					//外设数据大小为半字，即两个字节   
//	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;							//存储器大小也为半字 
//	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;												//循环传输模式 
//	DMA_InitStructure.DMA_Priority = DMA_Priority_High;										  	//高优先级  
//	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;                                      //不使用FIFO
//	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;                           //FIFO阈值
//	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;                                 //存储器突发单次传输
//	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;                         //外设突发单次传输
//	DMA_Init(DMA2_Stream0, &DMA_InitStructure);													//初始化DMA Stream  
//	DMA_Cmd(DMA2_Stream0, ENABLE); 
//	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);                                        //ADC1时钟使能
//	ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;									//独立模式
//	ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div4;									//预分频4分频。ADCCLK=PCLK2/4=84/4=21Mhz,ADC时钟最好不要超过36Mhz 
//	ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles;				//两个采样阶段之间的延迟5个时钟
//	ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled; 					//DMA失能
//	ADC_CommonInit(&ADC_CommonInitStructure);													//初始化

//	ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b; 									    //12位转换精度 
//	ADC_InitStructure.ADC_ScanConvMode = ENABLE;                                                //扫描模式用于多通道转换
//	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;                                          //连续转换
//	ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;                 //不用外部触发
//	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;                                      //数据右对齐      
//	ADC_InitStructure.ADC_NbrOfConversion = 2;                                                  //转换通道数   
//	ADC_Init(ADC1, &ADC_InitStructure);  
//	ADC_Cmd(ADC1, ENABLE);
//	
//	ADC_RegularChannelConfig(ADC1, ADC_CHANNEL[this->adc], (this->adc)+1, ADC_SampleTime_15Cycles);  	 //设置转换通道的顺序   
////	ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);                                          	//控制DMA传输一组数据后发不发送DMA请求，与ADC转换后发送DMA请求无关  
//	ADC_Cmd(ADC1, ENABLE);    
//	ADC_SoftwareStartConv(ADC1);                                                                //使用软件触发
//	ADC_DMACmd(ADC1, ENABLE); */
}
float M_ADC::get_volt(int ch)
{
	//return ((ADC_ConvertedValue[this->adc] * 3.3 * battery_s) / 4095.0);
	return ((((ADC_ConvertedValue[ch])*3.3))/4095.0);
}

float M_ADC::get_battery_notifier()
{
//	float volt = get_volt();
//	if(volt > volt_max)
//		volt = volt_max;
		return 0;
//	return ((volt- volt_min) / (volt_max - volt_min) * 100);
}

bool M_ADC::get_battery_low()
{
	if(get_battery_notifier() > threshold)
		return false;
	else
		return true;
}
