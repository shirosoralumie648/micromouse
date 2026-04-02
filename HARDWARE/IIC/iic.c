#include "IIC.h"
#include "delay.h"


int16_t VALUE;
void IIC_Init(void)
{	
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    // 配置 SCL 引脚
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10|GPIO_Pin_11;;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT; // 输出模式
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD; // 开漏输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    IIC_SCL=1;
    IIC_SDA=1;

}


void IIC_Start(void)
{
      SDA_OUT(); 
      IIC_SCL = 0;
      IIC_SDA = 1;
       delay_us (10);
      IIC_SCL = 1;
       delay_us (10);
      IIC_SDA = 0;
       delay_us (10);
      IIC_SCL = 0;
       delay_us (10);
}

void IIC_Stop(void)
{ 
      SDA_OUT();
	    IIC_SCL = 0;
      IIC_SDA = 0;
      delay_us (10);
      IIC_SCL = 1;
      delay_us (10);
      IIC_SDA = 1;
      delay_us (10);
      IIC_SCL = 0;
      delay_us (10);
}

//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
uint8_t IIC_Wait_Ack(void)
{
    uint8_t ucErrTime=0;
    SDA_IN();      //SDA设置为输入  
    IIC_SDA = 1;
	  delay_us (10);	   
    IIC_SCL = 1;
	  delay_us (10); 
    while(READ_SDA)
    {
        ucErrTime++;
	if(ucErrTime>250)
	{
	    IIC_Stop();
	    return 1;
	}
    }
    IIC_SCL = 0;   
    return 0;  
}

void IIC_Ack(void)
{ 	
  	SDA_OUT();
		IIC_SCL = 0;
  	IIC_SDA = 0;
	  delay_us (10); 
	  IIC_SCL = 1;
  	delay_us (10); 
  	IIC_SCL = 0;
	  delay_us (10); 
}
//不产生ACK应答		    
void IIC_NAck(void)
{
		SDA_OUT();
		delay_us (10);
		IIC_SCL = 0;	
		IIC_SDA = 1;
		delay_us (10); 
		IIC_SCL = 1;
		delay_us (10); 
		IIC_SCL = 0;
		delay_us (10); 
}

//IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答			  
void IIC_Send_Byte(uint8_t txd)
{                        
    uint8_t t;   
    SDA_OUT(); 	    
    IIC_SCL = 0;
    for(t=0;t<8;t++)
    {   
      if((txd&0x80)>>7)
      {
          IIC_SDA = 1;
      }
      else
      {
          IIC_SDA = 0;
      }
        txd<<=1; 	  
        delay_us (10);   
       IIC_SCL = 1;
        delay_us (10);
       IIC_SCL = 0;	
        delay_us (10);
    }	 
}

//读1个字节，ack=1时，发送ACK，ack=0，发送nACK   
uint8_t IIC_Read_Byte(unsigned char ack)
{
	unsigned char i,receive=0;
	SDA_IN();//SDA设置为输入
        for(i=0;i<8;i++ )
	{
        IIC_SCL = 0; 
        delay_us (10);
        IIC_SCL = 1;
        receive<<=1;
        if(READ_SDA)//如果输入是高电平，++
					receive++;   
	     delay_us (10); 
  }					 
    if (!ack)
        IIC_NAck();//发送nACK
    else
        IIC_Ack(); //发送ACK   
    return receive;
}

uint8_t MPU6050_ReadI2C(uint8_t REG_Address)
{
	uint8_t REG_data;
	IIC_Start();                  //起始信号
	IIC_Send_Byte(SlaveAddress);  //发送设备地址+写信号
	REG_data=IIC_Wait_Ack();	   
	IIC_Send_Byte(REG_Address);   //发送存储单元地址，从0开始
	REG_data=IIC_Wait_Ack();	   
	IIC_Start();                  //起始信号
	IIC_Send_Byte(SlaveAddress+1);//发送设备地址+读信号
	REG_data=IIC_Wait_Ack();	   
  REG_data=IIC_Read_Byte(0);		//读取一个字节,不继续再读,发送NAK,读出寄存器数据
	IIC_Stop();	                  //停止信号
	return REG_data;
}

void MPU6050_WriteI2C(uint8_t REG_Address,uint8_t REG_data)
{
    IIC_Start();                   //起始信号
    IIC_Send_Byte(SlaveAddress);   //发送设备地址+写信号
    IIC_Wait_Ack();	   
    IIC_Send_Byte(REG_Address);    //内部寄存器地址
    IIC_Wait_Ack(); 	 										  		   
    IIC_Send_Byte(REG_data);       //内部寄存器数据
    IIC_Wait_Ack(); 	 										  		   
    IIC_Stop();                    //发送停止信号
}

void MPU6050_Init(void)
{
	  IIC_Init();
    MPU6050_WriteI2C(PWR_MGMT_1, 0x00);	//解除休眠状态
		MPU6050_WriteI2C(PWR_MGMT_2, 0x00);
    MPU6050_WriteI2C(SMPLRT_DIV, 0x07);//陀螺仪采样率分频寄存器 0000 0111  采样率= 1000/(7+1)=125hz 	采样频率 = 陀螺仪输出频率 / (1+SMPLRT_DIV)
    MPU6050_WriteI2C(CONFIG, 0x06);//配置寄存器，配置陀螺仪的带宽5Hz,延迟18.6ms，角速度传感器的输出速率1Khz
    MPU6050_WriteI2C(GYRO_CONFIG, 0x18);//陀螺仪配置寄存器，设置陀螺仪的满量程范围为±2000°/s
}

uint16_t GetData(uint8_t REG_Address)
{
	  
    uint8_t H,L;
    H=MPU6050_ReadI2C(REG_Address);
    L=MPU6050_ReadI2C(REG_Address+1);
	  VALUE=((H<<8)+L);
		return (H<<8)+L;

}

