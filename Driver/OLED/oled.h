#ifndef _OLED_H_
#define _OLED_H_
#include "stm32f4xx.h"
#include "stm32_iic.h"
#include "pconfig.h"
class OLED 
{
	public:
		void init(void);
		void SetPos(unsigned char x,unsigned char y);
		void Fill(unsigned char fill_Data);
		void CLS(void);
		void On(void);
		void Off(void);
		void ShowStr(unsigned char x,unsigned char y,const char ch[],unsigned char TextSize);
		void Lcd_Address(u8 page,u8 column);
		void Clear_Screen(void);
	private:
		Stm32IIC oled_iic;
};

#endif


