#include "stm32_iic.h"

GPIO_TypeDef* IIC_SCL_PORT[IICn] = {STARBOT_IMU_N_SCL_PORT,STARBOT_IMU_W_SCL_PORT, STARBOT_OLED_SCL_PORT};
GPIO_TypeDef* IIC_SDA_PORT[IICn] = {STARBOT_IMU_N_SDA_PORT, STARBOT_IMU_W_SDA_PORT, STARBOT_OLED_SDA_PORT};

const uint32_t  IIC_SCL_PORT_CLK[IICn] = {STARBOT_IMU_N_SCL_CLK, STARBOT_IMU_W_SCL_CLK, STARBOT_OLED_SCL_CLK};
const uint32_t  IIC_SDA_PORT_CLK[IICn] = {STARBOT_IMU_N_SDA_CLK, STARBOT_IMU_W_SDA_CLK, STARBOT_OLED_SDA_CLK};

const uint16_t  IIC_SCL_PIN[IICn] = {STARBOT_IMU_N_SCL_PIN, STARBOT_IMU_W_SCL_PIN, STARBOT_OLED_SCL_PIN};
const uint16_t  IIC_SDA_PIN[IICn] = {STARBOT_IMU_N_SDA_PIN, STARBOT_IMU_W_SDA_PIN, STARBOT_OLED_SDA_PIN};

Stm32IIC::Stm32IIC()
{

}
void Stm32IIC::update(IIC_TypeDef iic_)
{
     iic = iic_;
}
void Stm32IIC::begin(void)
{
	GPIO_InitTypeDef GPIO_InitStructer;
	RCC_AHB1PeriphClockCmd(IIC_SCL_PORT_CLK[this->iic], ENABLE);//使能时钟
	RCC_AHB1PeriphClockCmd(IIC_SDA_PORT_CLK[this->iic], ENABLE);//使能时钟
	
	GPIO_InitStructer.GPIO_Pin = IIC_SCL_PIN[this->iic];	    
	GPIO_InitStructer.GPIO_Mode = GPIO_Mode_OUT; 
	GPIO_InitStructer.GPIO_OType = GPIO_OType_OD;
	GPIO_InitStructer.GPIO_Speed = GPIO_Speed_100MHz;	
	GPIO_Init(IIC_SCL_PORT[this->iic], &GPIO_InitStructer);
	
	GPIO_InitStructer.GPIO_Pin = IIC_SDA_PIN[this->iic];
	GPIO_Init(IIC_SDA_PORT[this->iic], &GPIO_InitStructer); 
	
	tx_buf_idx = 0;
    tx_buf_overflow = false;
    rx_buf_idx = 0;
    rx_buf_len = 0;
}
void Stm32IIC::sda_out(void)
{
	GPIO_InitTypeDef GPIO_InitStructer;
	RCC_AHB1PeriphClockCmd(IIC_SDA_PORT_CLK[this->iic], ENABLE);//使能时钟
	GPIO_InitStructer.GPIO_Pin = IIC_SDA_PIN[this->iic];	 
    GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_InitStructer.GPIO_Mode=GPIO_Mode_OUT;
	GPIO_InitStructer.GPIO_OType = GPIO_OType_OD;
	GPIO_Init(IIC_SDA_PORT[this->iic], &GPIO_InitStructer);  

}
void  Stm32IIC::sda_in(void)
{
	GPIO_InitTypeDef GPIO_InitStructer;
	RCC_AHB1PeriphClockCmd(IIC_SDA_PORT_CLK[this->iic], ENABLE);//使能时钟
	GPIO_InitStructer.GPIO_Pin = IIC_SDA_PIN[this->iic];	 
    GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
    GPIO_InitStructer.GPIO_Mode=GPIO_Mode_IN;
	GPIO_InitStructer.GPIO_OType = GPIO_OType_OD;
	GPIO_Init(IIC_SDA_PORT[this->iic], &GPIO_InitStructer); 
}
int Stm32IIC::sda_read()
{
	return GPIO_ReadInputDataBit(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);
}
void  Stm32IIC::Start(void)
{
	sda_out();
	GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]); 				//SDA_H
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 				//SCL_H
	delay_us(IIC_DELAY);
	GPIO_ResetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);			//SDA_L
	delay_us(IIC_DELAY);
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_L
//	delay_us(IIC_DELAY);
}
void Stm32IIC::Stop(void)
{   
	sda_out();
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 			//SCL_L
	GPIO_ResetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);			//SDA_L
	delay_us(IIC_DELAY);
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 				//SCL_H
	GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);	 			//SDA_H
	delay_us(IIC_DELAY);
}
//函数原型:		uint8_t Stm32IIC::Read_Ack(void)
// 功 能:	    读取ACK
uint8_t Stm32IIC::Read_Ack(void)
{
    uint8_t ReAck;
	sda_in();
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 				//SCL_H	
	delay_us(IIC_DELAY);
	ReAck=(uint8_t)(IIC_SDA_PORT[this->iic]->IDR&IIC_SDA_PIN[this->iic]) >>0;   //Read SDA
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_L
	delay_us(IIC_DELAY);
	return ReAck;
}
//函数原型:		void Stm32IIC::Write_OneByte(uint8_t Dat)
//功　　能:	    写入、发送一个字节的数据
//输入	Dat     写入的数据
void Stm32IIC::Write_OneByte(uint8_t Dat)
{
	uint8_t i;  
	sda_out();
	for(i=0;i<8;i++)
	{  
		GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_L
		delay_us(IIC_DELAY);
		if(Dat&0x80)
		{
			GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);	 		//SDA_H
		}
		else
		{
			GPIO_ResetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);		//SDA_L
		}
		Dat<<=1;
		GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 				//SCL_H
		delay_us(IIC_DELAY);
		GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_L
		delay_us(IIC_DELAY);
	}
	Read_Ack();
}
//函数原型:		u8 Stm32IIC::Read_OneByte(void)
//功　　能:	    读取、接收一个字节的数据
u8 Stm32IIC::Read_OneByte(void)
{  
    u8 data,i;
	GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);	 			   	//SDA_H
	delay_us(IIC_DELAY);
    for(i=0;i<8;i++)
    {
        data<<=1;
		GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_L
        delay_us(IIC_DELAY);
		GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 				//SCL_H
        delay_us(IIC_DELAY);
        if(GPIO_ReadInputDataBit(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]))  //Read SDA
            data=data | 0x01;
        else 
            data=data & 0xFE;
    }
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);				//SCL_L
	delay_us(IIC_DELAY);
    return data;
}
//函数原型:		bool Stm32IIC::get_ack() 
//功　　能:	    获取ACK
bool Stm32IIC::get_ack() 
{   
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);		//SCL_L
	delay_us(IIC_DELAY);
	GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);			//SDA_H
	delay_us(IIC_DELAY);
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_H
	bool ret = !sda_read();
	delay_us(IIC_DELAY);
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);		//SCL_L
	return ret;
}

//函数原型:		void Stm32IIC::send_ack() 
//功　　能:	    发送ACK
void Stm32IIC::send_ack() 
{   
	GPIO_ResetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);		//SDA_L
	delay_us(IIC_DELAY);
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_H
	delay_us(IIC_DELAY);
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);		//SCL_L
}
//函数原型:		void Stm32IIC::send_nack() 
//功　　能:	    发送NACK
void Stm32IIC::send_nack() 
{  
	GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);			//SDA_H
	delay_us(IIC_DELAY);
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_H
	delay_us(IIC_DELAY);
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);		//SCL_L
}
//函数原型:		uint8_t Stm32IIC::shift_in() 
//功　　能:	    读取、接收数据
uint8_t Stm32IIC::shift_in() 
{
    uint8_t data = 0;
    GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);			//SDA_H
    int i;
    for (i = 0; i < 8; i++) 
	{   
		delay_us(IIC_DELAY);
		GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);		//SCL_H
        data |= sda_read() << (7-i);
		delay_us(IIC_DELAY);
        GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);	//SCL_L
    }
    return data;
}
//函数原型:		uint8_t Stm32IIC::shift_in() 
//功　　能:	    发送、写入数据
void Stm32IIC::shift_out(uint8_t val) 
{
    int i;
    for (i = 0; i < 8; i++) 
	{
		if(!!(val& (1<<(7-i))) == 0)
		{
			GPIO_ResetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);		//SDA_L
		}
		if(!!(val& (1<<(7-i))) == 1)
		{
			GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);		//SDA_H
		}
		delay_us(IIC_DELAY);		
		GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_H
        delay_us(IIC_DELAY);
		GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 				//SCL_L
    }
}
//函数原型:		uint8_t Stm32IIC::process()
//功　　能:	    发送、写入 接收、读取 数据实现函数
uint8_t Stm32IIC::process() 
{
    itc_msg.xferred = 0;
    uint8_t sla_addr = (itc_msg.addr << 1);
    if (itc_msg.flags == I2C_MSG_READ) 
	{
        sla_addr |= I2C_READ;
    }
    Start();
    // shift out the address we're transmitting to
    shift_out(sla_addr);
    if (!get_ack()) 
	{
		Stop();// Roger Clark. 20141110 added to set clock high again, as it will be left in a low state otherwise
        return ENACKADDR;
    }
    // Recieving
    if (itc_msg.flags == I2C_MSG_READ) 
	{
        while (itc_msg.xferred < itc_msg.length) 
		{
            itc_msg.data[itc_msg.xferred++] = shift_in();
            if (itc_msg.xferred < itc_msg.length) 
			{
                send_ack();
            } 
			else 
			{
                send_nack();
            }
        }
    }
    // Sending
    else 
	{
        for (uint8_t i = 0; i < itc_msg.length; i++)
		{
            shift_out(itc_msg.data[i]);
            if (!get_ack()) 
			{
				Stop();// Roger Clark. 20141110 added to set clock high again, as it will be left in a low state otherwise
                return ENACKTRNS;
            }
            itc_msg.xferred++;
        }
    }
    Stop();
    return SUCCESS;
}

//函数原型:		void Stm32IIC::WriteCmd(uint8_t Cmd)
//功　　能:	    写入、发送指令
//输入	Cmd     写入、发送的指令
void Stm32IIC::WriteCmd(uint8_t Cmd)
{
	Start();
	Write_OneByte(0x78);
	//Read_Ask();
	Write_OneByte(0x00);
	//Read_Ask();
	Write_OneByte(Cmd);
	//Read_Ask();
	Stop();
}
//函数原型:		void Stm32IIC::WriteDat(uint8_t Data)
//功　　能:	    写入、发送数据
//输入	Cmd     写入、发送的数据
void Stm32IIC::WriteDat(uint8_t Data)
{
	Start();
	Write_OneByte(0x78);
	//Read_Ask();
	Write_OneByte(0x40);
	//Read_Ask();
	Write_OneByte(Data);
	//Read_Ask();
	Stop();
}
//函数原型:		int Stm32IIC::Write_Addr_Data(uint8_t addr, uint8_t reg, uint8_t len, uint8_t *data)
//功　　能:	    向指定的地址写入、发送数据一定长度的字符串或数组
int Stm32IIC::Write_Addr_Data(uint8_t addr, uint8_t reg, uint8_t len, uint8_t *data)
{
	int i;
    Write_OneByte(addr << 1 );
    if (!Wait_Ack_Reply()) 
	{
        Stop();
        return 1;
    }
    Write_OneByte(reg);
    Wait_Ack_Reply();
	for (i = 0; i < len; i++) 
	{
        Write_OneByte(data[i]);
        if (!Wait_Ack_Reply()) 
		{
            Stop();
            return 0;
        }
    }
    Stop();
    return 0;

}
//函数原型:		int Stm32IIC::Read_Addr_Data(uint8_t addr, uint8_t reg, uint8_t len, uint8_t *buf)
//功　　能:	    读取、接收指定地址一定长度的字符串或数组
int Stm32IIC::Read_Addr_Data(uint8_t addr, uint8_t reg, uint8_t len, uint8_t *buf)
{
    Write_OneByte(addr << 1);
    if (!Wait_Ack_Reply()) 
	{
        Stop();
        return 1;
    }
    Write_OneByte(reg);
    Wait_Ack_Reply();
    Start();
    Write_OneByte((addr << 1)+1);
    Wait_Ack_Reply();
    while (len) {
        if (len == 1)
            *buf = Read_Byte_Ack(0);
        else
            *buf = Read_Byte_Ack(1);
        buf++;
        len--;
    }
    Stop();
    return 0;
}
//函数原型:		uint8_t Stm32IIC::Read_DeviceAddr_OneByte(uint8_t Addr,uint8_t addr)
//功　　能:	    读取指定设备 指定寄存器的一个值
//输入	Addr    目标设备地址
//		addr	寄存器地址
//返回   读出来的值
uint8_t Stm32IIC::Read_DeviceAddr_OneByte(uint8_t Addr,uint8_t addr)
{
	uint8_t res=0;
	Start();	
	Write_OneByte(Addr);	   //发送写命令
	res++;
	Wait_Ack_Reply();
	Write_OneByte(addr); res++;  //发送地址
	Wait_Ack_Reply();	  
	//IIC_Stop();//产生一个停止条件	
	Start();
	Write_OneByte(Addr+1); res++;          //进入接收模式			   
	Wait_Ack_Reply();
	res=Read_Byte_Ack(0);	   
    Stop();//产生一个停止条件
	return res;
}
//函数原型:		int Stm32IIC::Wait_Ack_Reply(void)
// 功 能:	    等待ACK应答
//返回  int:  	0 无ACK应答  1有ACK应答
int Stm32IIC::Wait_Ack_Reply(void)
{
	u8 ucErrTime=0;
	sda_in();      																//SDA Set Input
	GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);	 			//SDA_H
	delay_us(1);	   
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 				//SCL_H
	delay_us(1);	 
//	while((uint8_t)(IIC_SDA_PORT[this->iic]->IDR&IIC_SDA_PIN[this->iic]) >>0)  	//Read SDA
	while(sda_read())
	{
		ucErrTime++;
		if(ucErrTime>250)
		{
			Stop();
			return 1;
		}
//	  delay_us(1);
	}
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_L  
	return 0;  
} 
//函数原型:		void Stm32IIC::Generate_Ack_Reply(void)
// 功 能:	    产生ACK应答
void Stm32IIC::Generate_Ack_Reply(void)
{   
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 			//SCL_L
	sda_out();                                                                  //SDA_OUT
	GPIO_ResetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);			//SDA_L
	delay_us(2);
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);	 			//SCL_H
	delay_us(2);
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 			//SCL_L	
}
//函数原型:		void Stm32IIC::NoGenerate_Ack_Reply(void)
// 功 能:	    不产生ACK应答
void  Stm32IIC::NoGenerate_Ack_Reply(void)
{   
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 			//SCL_L
	sda_out();                                                                  //SDA_OUT
	GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);				//SDA_H
	delay_us(2);
	GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);	 			//SCL_H
	delay_us(2);
	GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 			//SCL_L	
}
//IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答			  
void Stm32IIC::Send_Byte(u8 txd)
{                        
    u8 t;   
	sda_out();//SDA设置为输出	    
    GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);//SCL_L 拉低时钟开始数据传输
    for(t=0;t<8;t++)
    {              
        if(((txd&0x80)>>7) == 0)
		{
			GPIO_ResetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);		//SDA_L
		}
		if(((txd&0x80)>>7) == 1)
		{
			GPIO_SetBits(IIC_SDA_PORT[this->iic], IIC_SDA_PIN[this->iic]);			//SDA_H
		}
        txd<<=1; 	  
		delay_us(2);   //对TEA5767这三个延时都是必须的
		GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);				//SCL_H IIC_SCL=1;
		delay_us(2); 
		GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 			//SCL_L IIC_SCL=0;	
		delay_us(2);
    }	 
} 	 
//函数原型:		u8 Stm32IIC::Read_Byte_Ack(uint8_t ack)
//功　　能:	    读取、接收一个字节数据 ACK应答方式
u8 Stm32IIC::Read_Byte_Ack(uint8_t ack)
{
	uint8_t i,receive=0;
	sda_in();//SDA设置为输入
    for(i=0;i<8;i++ )
	{
		GPIO_ResetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]); 			//SCL_L
		delay_us(2);
		GPIO_SetBits(IIC_SCL_PORT[this->iic], IIC_SCL_PIN[this->iic]);			//SCL_H
		receive<<=1;
		if(sda_read())
			receive++;
		delay_us(1);
    }					 
    if (!ack)
		NoGenerate_Ack_Reply();														//发送nACK  
    else
        Generate_Ack_Reply(); 														//发送ACK 
    return receive;
}

Stm32IIC::~Stm32IIC()
{

}




