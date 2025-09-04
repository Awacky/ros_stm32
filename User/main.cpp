#include "main.h"

//小车参数配置变量
static int debug_base = 1;				//电机调试标志位,先调试电机方向，方向不对则需要手动更换电机接线或者修改电机转动方向标志位
static int is_info_show_ = 1;			//电机PID调试数据显示标志位
static int cmd_mode = 2; 				//1->点动触发方式 2->连续触发方式
int Direction_motor1_rotation = 1;//电机转动方向 硬件版本1.2.5及以下版本 板载驱动A4950 该标志位不可用（无效）
int Direction_motor2_rotation = 1;//电机转动方向 硬件版本1.2.5及以下版本 板载驱动A4950 该标志位不可用（无效）
int Direction_motor3_rotation = 1;//电机转动方向 硬件版本1.2.5及以下版本 板载驱动A4950 该标志位不可用（无效）
int Direction_motor4_rotation = 1;//电机转动方向 硬件版本1.2.5及以下版本 板载驱动A4950 该标志位不可用（无效）
int Direction_encoder1_value = 1;  //编码器转动方向
int Direction_encoder2_value = -1; //编码器转动方向
int Direction_encoder3_value = 1;  //编码器转动方向
int Direction_encoder4_value = -1; //编码器转动方向 

int Motor1_Out_Pwm_ = 0;
int Motor2_Out_Pwm_ = 0;
int Motor3_Out_Pwm_ = 0;
int Motor4_Out_Pwm_ = 0;

int Motor1_Expectations_ = 0;
int Motor2_Expectations_ = 0;
int Motor3_Expectations_ = 0;
int Motor4_Expectations_ = 0;

int Motor1_Feedback_ = 0;
int Motor2_Feedback_ = 0;
int Motor3_Feedback_ = 0;
int Motor4_Feedback_ = 0;

int MotorDriveType = 1;			  //电机驱动类型 1->A4950 2->BTN7970

//线速度角速度变量
double g_req_linear_vel_x = 0;
double g_req_linear_vel_y = 0;
double g_req_angular_vel_z = 0;
//电池相关信息变量
float data_voltage;
float data_electricity;
float bat_scale = 11.6;
char bat_str[100];
//舵机参数变量
float max_steering_angle_s = 0.415;   	//最大转动角度值，单位弧度
int   initial_turning_angle = 0;    	  //转向舵机初始转向值，单位度
float base_steering_angle = 0; 			    //转向舵机角度值，单位度
float current_steering_angle;       	  //转向舵机转向值，单位弧度

//IMU变量
bool is_first = true;
imu_check imu_check_data;
//  超声波使能变量
int is_sonar1 = 0;
int is_sonar2 = 0; 
int is_sonar3 = 0;
//  舵机输出使能变量
int is_servo1 = 0;
int is_servo2 = 0;
int is_servo3 = 0;
int is_servo4 = 0;

static float k_p = 0.3,k_i = 0.1,k_d = 0.1;
static float counts_per_rev = 1560; 		//轮子转动一圈，编码器的计数值 减速比*编码器线速*4
static int max_rpm = 366; 					//电机最大转速
static float wheel_diameter = 0.065;		//轮子直径
static float wheel_circumference_s = 0.0;   //轮子周长
static float lr_wheels_distance = 0.25;		//轮子左右间距
static float fr_wheels_distance = 0.25;		//轮子前后间距
static int pwm_max = 255, pwm_min = -255;	//PWM输出最大最小值
//
bool OnOff = true;
//
int is_emergency_stop = 0;
//
//发布时间变量
uint32_t previous_command_time = 0;
uint32_t previous_battery_debug_time = 0;
uint32_t previous_debug_time = 0;
uint32_t previous_imu_time = 0;
uint32_t previous_control_time = 0;
uint32_t previous_sonar_time = 0;
uint32_t publish_vel_time = 0;

int imu_pubilsh_rate = 70;    //hz IMU发布速度
int sonar_pubilsh_rate = 70;  //hz IMU发布速度
int vel_publish_rate = 50; 	  //hz IMU发布速度
int bat_publish_rate = 2;     //hz 电压发布速度
int debug_rate =  1;          //hz 调试信息发布速度
float a1_cmd_proportion_s = 1.0;

//实例化
BEEP beep;
Emergency_Stop stop;
LED led;
OLED oled;
M_ADC bat;
POWER_KEY power_key;
Gy85 imu_gy85;
MPU9250 imu_mpu9250;
MPU6050 imu_mpu6050;
MPU6500 imu_mpu6500;

Encoder motor1_encoder;
Encoder motor2_encoder;
Encoder motor3_encoder;
Encoder motor4_encoder;
Encoder esc1_encoder;

Motor   motor1;
Motor   motor2;
Motor   motor3;
Motor   motor4;

PID motor1_pid;
PID motor2_pid;
PID motor3_pid;
PID motor4_pid;
PID esc_pid;

Servo   servo1;
Servo   servo2;
Servo   servo3;
Servo   servo4;
Kinematics kinematics;
USB_OTG_CORE_HANDLE    USB_OTG_dev;

void debug_device();
void pid_callback( const starrobot_msgs::PID& pid);
void command_callback( const geometry_msgs::Twist& cmd_msg);
void swerve_callback(const std_msgs::Int16& esc_date);
void servo_callback(const starrobot_msgs::Servo& servo_data);
float steer(float steering_angle);
float mapFloat(float x, float in_min, float in_max, float out_min, float out_max);

imu_check is_imu_check;
static int ps2_checks;
PSTwo_Data Ps2_data;
ros::NodeHandle nh;

starrobot_msgs::Imu        raw_imu_msg;
starrobot_msgs::Velocities raw_vel_msg;
starrobot_msgs::Battery    raw_bat_msg;
starrobot_msgs::Sonar      raw_sonar_msg;
starrobot_msgs::info_show  raw_info_show_msg;

ros::Subscriber<geometry_msgs::Twist> cmd_sub("cmd_vel", command_callback);
ros::Subscriber<starrobot_msgs::PID> pid_sub("pid", pid_callback);
ros::Subscriber<std_msgs::Int16> swerve_sub("initial_angle",swerve_callback); 
ros::Subscriber<starrobot_msgs::Servo>servo_sub("servo",servo_callback); 

ros::Publisher raw_vel_pub("raw_vel", &raw_vel_msg);
ros::Publisher raw_imu_pub("raw_imu", &raw_imu_msg);
ros::Publisher raw_battery_pub("battery", &raw_bat_msg);
ros::Publisher raw_sonar_pub("sonar", &raw_sonar_msg);
ros::Publisher raw_info_show_pub("info_show", &raw_info_show_msg);
void initParam()
{	
	wheel_circumference_s = PI*wheel_diameter;
	SetTime_counts_per_rev(counts_per_rev);
	imu_mpu6050.init(IMU_N);
	motor1_pid.update(pwm_min, pwm_max, k_p, k_i, k_d);
	motor2_pid.update(pwm_min, pwm_max, k_p, k_i, k_d);
	motor3_pid.update(pwm_min, pwm_max, k_p, k_i, k_d);
	motor4_pid.update(pwm_min, pwm_max, k_p, k_i, k_d);
	kinematics.update(max_rpm, wheel_diameter, lr_wheels_distance,fr_wheels_distance);
	motor1.update(MOTOR1,255,575,Direction_motor1_rotation,MotorDriveType);
	motor2.update(MOTOR2,255,575,Direction_motor2_rotation,MotorDriveType);
	motor3.update(MOTOR3,255,575,Direction_motor3_rotation,MotorDriveType);
	motor4.update(MOTOR4,255,575,Direction_motor4_rotation,MotorDriveType);
	motor1.init();
	motor2.init();	
	motor3.init();
	motor4.init();		
	motor1_encoder.update(ENCODER1);
	motor2_encoder.update(ENCODER2);
	motor3_encoder.update(ENCODER3);
	motor4_encoder.update(ENCODER4);	
	motor1_encoder.init();
	motor2_encoder.init();	
	motor3_encoder.init();
	motor4_encoder.init();	
}
void pid_callback(const starrobot_msgs::PID& pid)
{   
	motor1_pid.updateConstants(pid.p, pid.i, pid.d);
	motor2_pid.updateConstants(pid.p, pid.i, pid.d);
	motor3_pid.updateConstants(pid.p, pid.i, pid.d);
	motor4_pid.updateConstants(pid.p, pid.i, pid.d);
}
void command_callback(const geometry_msgs::Twist& cmd_msg)
{
    //callback function every time linear and angular speed is received from 'cmd_vel' topic
    //this callback function receives cmd_msg object where linear and angular speed are stored
    g_req_linear_vel_x = cmd_msg.linear.x;
    g_req_linear_vel_y = cmd_msg.linear.y;
    g_req_angular_vel_z = cmd_msg.angular.z;	
	
    previous_command_time = millis();
}
void swerve_callback(const std_msgs::Int16& swerve_servo)
{   
//  char base_debus_str[100];
	initial_turning_angle = swerve_servo.data;
	servo1.updateConstants(initial_turning_angle);
}
void servo_callback(const starrobot_msgs::Servo& servo_data)
{
	if(is_servo1)
		servo1.pos(servo_data.servo1);
	if(is_servo2)
		servo2.pos(servo_data.servo2);
	if(is_servo3)
		servo3.pos(servo_data.servo3);
	if(is_servo4)
		servo4.pos(servo_data.servo4);
		 		 		 		 
}
void move_base()
{   
	char base_debus[100];
	Kinematics::rpm req_rpm;
	if(stop.Get_Base_State() && is_emergency_stop)
	{
		g_req_linear_vel_x = 0;
		g_req_linear_vel_y = 0;
		g_req_angular_vel_z = 0;
	}
//	if(!ps2_checks)
//	{   
		if(!PS2_RedLight())
		{
			Ps2_data = PS2_Receive();
			if(Ps2_data.PS2_RX<125 || Ps2_data.PS2_RX>130\
				|| Ps2_data.PS2_RY<125 || Ps2_data.PS2_RY>130)
			{  
				g_req_linear_vel_x = (127-Ps2_data.PS2_RY);
				//g_req_linear_vel_x = (127-Ps2_data.PS2_RY)/128.0;
				g_req_angular_vel_z = (127-Ps2_data.PS2_RX)/128.0;
			if(fabs(g_req_angular_vel_z)<0.01)
			{
				g_req_angular_vel_z=0.0;
			}
			}
			if(Ps2_data.PS2_LX<125 || Ps2_data.PS2_LX>130)
			{
				g_req_linear_vel_y = (127-Ps2_data.PS2_LX )/128.0;
			}		
		}
//	}
	req_rpm = kinematics.getRPM(g_req_linear_vel_x, g_req_linear_vel_y, g_req_angular_vel_z);
	//the required rpm is capped at -/+ MAX_RPM to prevent the PID from having too much error
	//the PWM value sent to the motor driver is the calculated PID based on required RPM vs measured RPM
	Motor1_Expectations_ = req_rpm.motor1;
	Motor2_Expectations_ = req_rpm.motor2;
	Motor3_Expectations_ = req_rpm.motor3;
	Motor4_Expectations_ = req_rpm.motor4;		
	Motor1_Feedback_     = Motor_Rpm.Current_Rpm1*Direction_encoder1_value;
	Motor2_Feedback_     = Motor_Rpm.Current_Rpm2*Direction_encoder2_value;
	Motor3_Feedback_     = Motor_Rpm.Current_Rpm3*Direction_encoder3_value;
	Motor4_Feedback_     = Motor_Rpm.Current_Rpm4*Direction_encoder4_value;	
	if(debug_base)
	{
		motor1.spin(Motor1_Expectations_);
		motor2.spin(Motor2_Expectations_);	
		motor3.spin(Motor3_Expectations_);
		motor4.spin(Motor4_Expectations_);
	}
	else
	{ 		
		Motor1_Out_Pwm_      = motor1_pid.compute(Motor1_Expectations_,Motor1_Feedback_);
		Motor2_Out_Pwm_      = motor2_pid.compute(Motor2_Expectations_,Motor2_Feedback_);
		Motor3_Out_Pwm_      = motor3_pid.compute(Motor3_Expectations_,Motor3_Feedback_);
		Motor4_Out_Pwm_      = motor4_pid.compute(Motor4_Expectations_,Motor4_Feedback_);		
		motor1.spin(Motor1_Out_Pwm_);
		motor2.spin(Motor2_Out_Pwm_);
		motor3.spin(Motor3_Out_Pwm_);
		motor4.spin(Motor4_Out_Pwm_); 			
	}  
	Kinematics::velocities current_vel;	
	//get the required rpm for each motor based on required velocities
	current_vel = kinematics.getVelocities(Motor1_Feedback_,Motor2_Feedback_,Motor3_Feedback_,Motor4_Feedback_);
	

	raw_vel_msg.encoder_motor1 = Motor_Rpm.MotorEncoder1*wheel_circumference_s*Direction_encoder1_value;
	raw_vel_msg.encoder_motor2 = Motor_Rpm.MotorEncoder2*wheel_circumference_s*Direction_encoder2_value;
	raw_vel_msg.encoder_motor3 = Motor_Rpm.MotorEncoder3*wheel_circumference_s*Direction_encoder3_value;
	raw_vel_msg.encoder_motor4 = Motor_Rpm.MotorEncoder4*wheel_circumference_s*Direction_encoder4_value;
	raw_vel_msg.linear_x = current_vel.linear_x;
	raw_vel_msg.linear_y = current_vel.linear_y;
	raw_vel_msg.angular_z = current_vel.angular_z;
	//publish raw_vel_msg
	raw_vel_pub.publish(&raw_vel_msg);
	if(is_info_show_ || debug_base)
	{	
		raw_info_show_msg.Motor1_Out_Pwm = Motor1_Out_Pwm_;
		raw_info_show_msg.Motor2_Out_Pwm = Motor2_Out_Pwm_;
		raw_info_show_msg.Motor3_Out_Pwm = Motor3_Out_Pwm_;
		raw_info_show_msg.Motor4_Out_Pwm = Motor4_Out_Pwm_;
		raw_info_show_msg.Motor1_Expectations = Motor1_Expectations_;
		raw_info_show_msg.Motor2_Expectations = Motor2_Expectations_;
		raw_info_show_msg.Motor3_Expectations = Motor3_Expectations_;
		raw_info_show_msg.Motor4_Expectations = Motor4_Expectations_;
		raw_info_show_msg.Motor1_Feedback = Motor1_Feedback_;
		raw_info_show_msg.Motor2_Feedback = Motor2_Feedback_;
		raw_info_show_msg.Motor3_Feedback = Motor3_Feedback_;
		raw_info_show_msg.Motor4_Feedback = Motor4_Feedback_;	
		raw_info_show_pub.publish(&raw_info_show_msg);
	}
}
void stop_base()
{
    g_req_linear_vel_x = 0;
    g_req_linear_vel_y = 0;
    g_req_angular_vel_z = 0;
}
void check_imu()
{    
	imu_check_data = imu_mpu6050.check();
	if (!imu_check_data.acc){
		nh.logerror("Accelerometer NOT FOUND!");
	}   
	if (!imu_check_data.gyro){
		nh.logerror("Gyroscope NOT FOUND!");
	}   
	if (!imu_check_data.magn){
		nh.logerror("Magnetometer NOT FOUND!");
	}
	is_first = false;
}
void publish_imu()
{
	//geometry_msgs::Vector3 acceler, gyro, mag;
	//this function publishes raw IMU reading
	//measure accelerometer

	raw_imu_msg.linear_acceleration = imu_mpu6050.readAccelerometer();
	raw_imu_msg.angular_velocity = imu_mpu6050.readGyroscope();
	raw_imu_msg.magnetic_field = imu_mpu6050.readMagnetometer();
	//publish raw_imu_msg object to ROS
	raw_imu_pub.publish(&raw_imu_msg);
}
void publishBAT(float bat_voltage_,float bat_electricity_)
{
	raw_bat_msg.voltage = bat_voltage_;
	raw_bat_msg.electricity = bat_electricity_;
	raw_battery_pub.publish(&raw_bat_msg);
}

void oled_display()
{ 
	char speed_buf[50];
	sprintf(speed_buf,"Welcome starRobot");
	oled.ShowStr(12,0,speed_buf, 1);
	sprintf(speed_buf,"En_1:%d",Motor1_Feedback_);
	oled.ShowStr(0,1,speed_buf, 1);
	sprintf(speed_buf,"En_2:%d",Motor2_Feedback_);
	oled.ShowStr(0,2,speed_buf, 1);
	sprintf(speed_buf,"Voltage:%.2f V",data_voltage);
	oled.ShowStr(0,5,speed_buf, 1);
}
void pub_sonar(void)
{
//		if(is_sonar1)
//		{
//			  raw_sonar_msg.sonar1 = get_distance(Sonar1);//超声波初始化
//		}
//		if(is_sonar2)
//		{
//			  raw_sonar_msg.sonar2 = get_distance(Sonar2);//超声波初始化
//		}
//		if(is_sonar3)
//		{
//			  raw_sonar_msg.sonar3 = get_distance(Sonar3);//超声波初始化
//		}
//		if(is_sonar1 || is_sonar2 || is_sonar3)
//		{
//				raw_sonar_pub.publish(&raw_sonar_msg);
//		}
}	
int main(void) 
{ 
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);//设置系统中断优先级分组1第1组:抢占优先级1(0:1),抢占优先级3(0:7),
	SystemInit();
	initialise();
	USBD_Init(&USB_OTG_dev,USB_OTG_FS_CORE_ID,&USR_desc,&USBD_CDC_cb,&USR_cb);
	beep.init();
	oled.init();
	oled.Clear_Screen();
	led.init();
//	bat.update(M_ADC1);
	bat.init();
	power_key.init();
	stop.init();
	BaseBoard_TIM6_Init(999,8400);
	led.on_off(LED_R,true);
	USART2_Init(115200);     				//初始化串口
	USART3_Init(115200);     				//初始化串口
	beep.flashing(50,3);
	beep.on_off(false);
	oled_display();	
	PS2_Init();										//=====ps2驱动端口初始化
	PS2_SetInit();		 							//=====ps2配置初始化,配置“红绿灯模式”，并选择是否可以修改	
	ps2_checks = PS2_check();
	nh.initNode();	
	nh.advertise(raw_vel_pub);
	nh.advertise(raw_imu_pub);
	nh.advertise(raw_battery_pub);
	nh.advertise(raw_sonar_pub);
	nh.advertise(raw_info_show_pub);
	
	nh.subscribe(servo_sub);
	nh.subscribe(pid_sub);
	nh.subscribe(cmd_sub);
	nh.subscribe(swerve_sub);

	while (!nh.connected())
	{
		nh.spinOnce();
	}
	nh.loginfo("starrobot Connected!");
	initParam();
	nh.loginfo("starrobot Init Successful!");
	beep.flashing(50,3);
	beep.on_off(false);
	led.on_off(LED_R,false);
	led.on_off(LED_G,true);
	delay(100);
	while(1)
	{   
		led.on_off(LED_G,OnOff);
		if ((millis() - previous_control_time) >= (1000 / vel_publish_rate))
		{   	
			move_base();
			previous_control_time = millis();
		}
		if ((millis() - previous_command_time) >= 400)
		{	
			if(cmd_mode == 1)
				stop_base();
		}
		if ((millis() - previous_imu_time) >= (1000 / imu_pubilsh_rate))
		{
			if(is_first)
			{
				//sanity check if the IMU exits
				check_imu();
			} 
			else
			{
				//publish the IMU data
				publish_imu();
			}
			previous_imu_time = millis();
		}
		if((millis() - previous_battery_debug_time) >= (1000 / bat_publish_rate))
		{   
			data_voltage = bat.get_volt(0)*bat_scale;
			data_electricity = ((2.50-bat.get_volt(1))/0.61);
			if(data_electricity <0.0)
				data_electricity = 0.0;
			if(data_voltage < 11.30 && data_electricity < 1.0)
			{   
//				sprintf(bat_str,"If the battery voltage is too low, please charge it in time. Voltage value:%.3f",data_voltage);
//				nh.logwarn(bat_str);		
				//beep.flashing(150,3);		
			}
			publishBAT(data_voltage,data_electricity);
			previous_battery_debug_time = millis();		
		}
	  if( (millis() - previous_sonar_time) >= (1000 / sonar_pubilsh_rate))
		{   
			pub_sonar();
			previous_sonar_time = millis();		
		}
		if ((millis() - previous_debug_time) >= (1000 / debug_rate)) 
		{
			oled_display();
			previous_debug_time = millis();
			OnOff =!OnOff;
		}
		nh.spinOnce();
	}
	return 0;

}