#ifndef _M_ADC_H_
#define _M_ADC_H_ 
#include "pconfig.h"

class M_ADC {
	public:
		M_ADC();
		void update(float _threshold, float _volt_min, float _volt_max,M_ADC_TypeDef _adc);
		void init();
		float get_volt(int ch);
		float get_battery_notifier();
		bool get_battery_low();
	private:
		float threshold;
		float volt_min;
		float volt_max;
		float battery_s;
		M_ADC_TypeDef adc;
		__IO u16 ADC_ConvertedValue[2];
};

#endif // _BATTERY_H_
