/*
*********************************************************************************************************
*	模块名称： 软件iic
*	文件名称： myiic.h
*	说明备注：无
*	修改记录：无
*	版本号     日期          作者     说明
*	V1.0       22-8-1      	IOT趣制作&&www.funiot.xyz
*	Copyright by JIA
*********************************************************************************************************
*/
#ifndef __MYIIC_H
#define __MYIIC_H
#include "sys.h"

///////////////////////////////////////////////////////////
/*头文件包含区*/

///////////////////////////////////////////////////////////
/*宏定义区*/

//IO方向设置
//PB7-SDA									
//CRL:7-0
#define SDA_IN()  {GPIOB->CRL&=0X0FFFFFFF;GPIOB->CRL|=(u32)8<<28;}
#define SDA_OUT() {GPIOB->CRL&=0X0FFFFFFF;GPIOB->CRL|=(u32)3<<28;}

//PB0-SDA
//#define SDA_IN()  	{GPIOB->CRL&=0XFFFFFFF0;GPIOB->CRL|=8;}
//#define SDA_OUT() 	{GPIOB->CRL&=0XFFFFFFF0;GPIOB->CRL|=3;}

//PB9-SDA
//#define SDA_IN()  {GPIOB->MODER&=~(3<<(9*2));GPIOB->MODER|=0<<9*2;}	//PB9输入模式
//#define SDA_OUT() {GPIOB->MODER&=~(3<<(9*2));GPIOB->MODER|=1<<9*2;} //PB9输出模式

//PB11-SDA
//#define SDA_IN()  {GPIOB->CRH&=0XFFFF0FFF;GPIOB->CRH|=(u32)8<<12;}
//#define SDA_OUT() {GPIOB->CRH&=0XFFFF0FFF;GPIOB->CRH|=(u32)3<<12;}

#define IIC_GPIO_PORT 						GPIOB
#define IIC_GPIO_RCC_PORT 				RCC_APB2Periph_GPIOB
#define IIC_SCL_GPIO_PIN 					GPIO_Pin_6
#define IIC_SDA_GPIO_PIN 					GPIO_Pin_7
#define IIC_SCL_GPIO_PIN_NUM 			6
#define IIC_SDA_GPIO_PIN_NUM 			7

//IO操作函数	 
#define IIC_SCL    	PBout(IIC_SCL_GPIO_PIN_NUM) 			//SCL
#define IIC_SDA    	PBout(IIC_SDA_GPIO_PIN_NUM) 			//SDA
#define READ_SDA   	PBin(IIC_SDA_GPIO_PIN_NUM)  			//输入SDA
///////////////////////////////////////////////////////////
/*外部变量声明区*/

//IIC所有操作函数
void IIC_Init(void);                //初始化IIC的IO口				 
void IIC_Start(void);								//发送IIC开始信号
void IIC_Stop(void);	  						//发送IIC停止信号
void IIC_Send_Byte(u8 txd);					//IIC发送一个字节
u8 IIC_Read_Byte(unsigned char ack);//IIC读取一个字节
u8 IIC_Wait_Ack(void); 							//IIC等待ACK信号
void IIC_Ack(void);									//IIC发送ACK信号
void IIC_NAck(void);								//IIC不发送ACK信号
void IIC_Write_One_Byte(u8 daddr,u8 addr,u8 data);
u8 IIC_Read_One_Byte(u8 daddr,u8 addr);	  

///////////////////////////////////////////////////////////
/*函数声明区*/

///////////////////////////////////////////////////////////
#endif
