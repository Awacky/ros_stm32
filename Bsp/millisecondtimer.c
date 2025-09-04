#ifdef __cplusplus
extern "C" {
#endif

#include "millisecondtimer.h"

volatile uint32_t _counter;
volatile uint32_t _uscounter;
volatile uint32_t _xvalue;	
	
void initialise(void) 
{
	_counter = 0;
	_uscounter = 0;
	_xvalue = 1;
	SysTick_Config(SystemCoreClock / 1000000);
}

void delay(uint32_t millis)                          //∫¡√Î—” ±
{ 
	uint32_t target;
	
	target = _counter + millis;
	while(_counter < target);
} 
void delay_us(uint32_t valve_us)                      //Œ¢√Ó—” ±
{
	uint32_t target_us;
	target_us = _uscounter + valve_us;
	while(_uscounter<target_us);
}
void SysTick_Handler(void) 
{
	_uscounter++;
	if(_uscounter%(_xvalue*1000)==0)
	{
			_counter++;
			_xvalue++;
	}
}

uint32_t millis(void) 
{
	return _counter;
}

void reset(void) 
{
	_counter = 0;
}

//volatile uint32_t _counter;

//void initialise(void) 
//{
//	_counter = 0;
//	SysTick_Config(SystemCoreClock / 1000);
//}

//void delay_us(uint32_t us) {  //practical limit of 25,000us
//	uint32_t cl=CLOCK;
//  us = us * cl / (4*1000);
//	while (us) {
//     us--;
// }
//}

//void delay(uint32_t millis) 
//{
//	uint32_t target;

//	target = _counter + millis;
//	while(_counter < target);
//} 

//void SysTick_Handler(void) 
//{
//	_counter++;
//}

//uint32_t millis(void) 
//{
//	return _counter;
//}

//void reset(void) 
//{
//	_counter = 0;
//}

#ifdef __cplusplus
}
#endif

