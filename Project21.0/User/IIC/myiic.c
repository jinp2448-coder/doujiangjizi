/*
*********************************************************************************************************
*	模块名称： 软件iic模块
*	文件名称： myiic.c
*	说明备注： 无
*	修改记录： 无
*	版本号     日期          作者     									说明
*	V1.0       22-8-1      	 IOT趣制作&&www.funiot.xyz
*	Copyright by JIA
*********************************************************************************************************
*/
///////////////////////////////////////////////////////////
/*头文件包含区*/

#include "myiic.h"
#include "core_delay.h" 

///////////////////////////////////////////////////////////
/*宏定义区*/


///////////////////////////////////////////////////////////
/*外部变量声明区*/

///////////////////////////////////////////////////////////
/*函数声明区*/

///////////////////////////////////////////////////////////
/*函数实体区*/
//初始化IIC
void IIC_Init(void)
{					     
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(	IIC_GPIO_RCC_PORT, ENABLE );	//使能GPIOB时钟
	   
	GPIO_InitStructure.GPIO_Pin = IIC_SDA_GPIO_PIN | IIC_SCL_GPIO_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP ;   //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(IIC_GPIO_PORT, &GPIO_InitStructure);
	GPIO_SetBits(IIC_GPIO_PORT,IIC_SDA_GPIO_PIN | IIC_SCL_GPIO_PIN); 	//PB0,PB1 输出高

}

//产生IIC起始信号
void IIC_Start(void)
{
	SDA_OUT();     //sda线输出
	IIC_SDA=1;	  	  
	IIC_SCL=1;
	Delay_us(4);
	Delay_us(4);
 	IIC_SDA=0;//START:when CLK is high,DATA change form high to low 
	Delay_us(4);
	Delay_us(4);
	IIC_SCL=0;//钳住I2C总线，准备发送或接收数据 
}	  
//产生IIC停止信号
void IIC_Stop(void)
{
	SDA_OUT();//sda线输出
	IIC_SCL=0;
	IIC_SDA=0;//STOP:when CLK is high DATA change form low to high
 	Delay_us(4);	
	IIC_SCL=1; 
	Delay_us(4);
	IIC_SDA=1;//发送I2C总线结束信号
	Delay_us(4);		
	Delay_us(4);	
}
//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
u8 IIC_Wait_Ack(void)
{
	u8 ucErrTime=0;
	SDA_IN();      //SDA设置为输入  
//	PB7int();
//	IIC_SDA=1;
	Delay_us(4);
	IIC_SCL=1;
	Delay_us(1);	 
	while(READ_SDA)
	{
		ucErrTime++;
		if(ucErrTime>250)
		{
			IIC_Stop();
			return 1;
		}
	}
	Delay_us(4);
	IIC_SCL=0;//时钟输出0 	
	Delay_us(4);	
	return 0;  
} 
//产生ACK应答
void IIC_Ack(void)
{
	IIC_SCL=0;
	IIC_SDA=0;
	Delay_us(4);
	SDA_OUT();
	IIC_SCL=1;
	Delay_us(4);
//	IIC_SDA=0;
//	delay_us(4);
//	IIC_SCL=1;
//	delay_us(4);
	IIC_SCL=0;
	Delay_us(4);
}
//不产生ACK应答		    
void IIC_NAck(void)
{
	IIC_SCL=0;
	SDA_OUT();
	IIC_SDA=1;
	Delay_us(4);
	IIC_SCL=1;
	Delay_us(4);
	IIC_SCL=0;
}					 				     
//IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答			  
void IIC_Send_Byte(u8 txd)
{                        
    u8 t;   
	SDA_OUT(); 	    
    IIC_SCL=0;//拉低时钟开始数据传输
    for(t=0;t<8;t++)
    {              
        //IIC_SDA=(txd&0x80)>>7;
		if((txd&0x80)>>7)
			IIC_SDA=1;
		else
			IIC_SDA=0;
		txd<<=1; 	  
		Delay_us(4);   //对TEA5767这三个延时都是必须的
		IIC_SCL=1;
		Delay_us(4); 
		IIC_SCL=0;	
		Delay_us(4);
    }	 
} 	    
//读1个字节，ack=1时，发送ACK，ack=0，发送nACK   
u8 IIC_Read_Byte(unsigned char ack)
{
	unsigned char i,receive=0;
	SDA_IN();//SDA设置为输入
    for(i=0;i<8;i++ )
	{
        IIC_SCL=0; 
        Delay_us(4);
		IIC_SCL=1;
        receive<<=1;
        if(READ_SDA)receive++;   
		Delay_us(3); 
    }					 
    if (!ack)
        IIC_NAck();//发送nACK
    else
        IIC_Ack(); //发送ACK   
    return receive;
}
///////////////////////////////////////////////////////////
