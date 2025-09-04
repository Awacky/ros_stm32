#ifndef _MAIN_H_
#define _MAIN_H_

#include "pconfig.h"
#include <stdio.h>
#include <string.h>
#include "hardwareserial.h"
#include "millisecondtimer.h"

#include "adc.h"
#include "Beep.h"
#include "encoder.h"
#include "gy85.h"
#include "Kinematics.h"
#include "led.h"
#include "motor.h"
#include "oled.h"
#include "PID.h"
#include "power_key.h"
#include "servo.h"
#include "sonar.h"
#include "stm32_iic.h"
#include "uart4.h"
#include "uart5.h"
#include "usart2.h"
#include "usart3.h"
#include "ws2812.h"
#include "pstwo.h"
#include "MPU9250.h"
#include "mpu6050.h"
#include "MPU6500.h"
#include "emergency_stop.h"
#include "time6.h"

#include "usbd_cdc_vcp.h"
#include "usbd_cdc_core.h"
#include "usbd_usr.h"
#include "usb_conf.h"
#include "usbd_desc.h"

#include <ros.h>
#include <ros/time.h>
#include <geometry_msgs/Vector3.h>
#include <geometry_msgs/Twist.h>
#include <starrobot_msgs/Battery.h>
#include <starrobot_msgs/Crash.h>
#include <starrobot_msgs/Fall.h>
#include <starrobot_msgs/Imu.h>
#include <starrobot_msgs/Infrared.h>
#include <starrobot_msgs/Key.h>
#include <starrobot_msgs/PID.h>
#include <starrobot_msgs/PowerKey.h>
#include <starrobot_msgs/Servo.h>
#include <starrobot_msgs/Sonar.h>
#include <starrobot_msgs/Velocities.h>
#include <std_msgs/Float32.h>
#include <std_msgs/Int16.h>
#include <starrobot_msgs/info_show.h>
#endif // _ENCODER_H_

