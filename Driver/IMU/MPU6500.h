#ifndef _MPU6500_H_
#define _MPU6500_H_

#include "pconfig.h"
#include "stm32_iic.h"
#include <geometry_msgs/Vector3.h>
#include "MPU9250.h"
class MPU6500
{   
	public:
		MPU6500();
		u8 init(IIC_TypeDef iic_);
		imu_check check();
		short Get_Temperature(void);
		geometry_msgs::Vector3 readAccelerometer(void);
		geometry_msgs::Vector3 readGyroscope(void);
		geometry_msgs::Vector3 readMagnetometer(void);
	private:
		imu_data_s Get_Gyroscope(void);
		imu_data_s Get_Accelerometer(void);
		imu_data_s Get_Magnetometer(void);
		u8 Set_Gyro_Fsr(u8 fsr);
		u8 Set_Accel_Fsr(u8 fsr);
		u8 Set_LPF(u16 lpf);
		u8 Set_Rate(u16 rate);
		u8 Read_Byte(u8 addr,u8 reg);
		u8 Write_Byte(u8 addr,u8 reg,u8 data);
		u8 Read_Len(u8 addr,u8 reg,u8 len,u8 *buf);
		u8 Write_Len(u8 addr,u8 reg,u8 len,u8 *buf);
		Stm32IIC Wirempu6500;
};
#endif





