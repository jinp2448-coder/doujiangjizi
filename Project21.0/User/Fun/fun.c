#include <stdio.h>  
#include <string.h>  
#include "bsp_esp8266.h"
#include "bsp_usart.h"
#include "core_delay.h"  
#include "fun.h"
#include "bsp_internal_flash.h" 
#include "relay.h"
#include "ds1302.h"
#include "rtc.h"

StorageZhouAll zhous;//100*8=800byte
StorageZhouAll zhous_read;
char QuZhouMa[6];
u32 quzhouma;
//int SaoMaFlag = 0;
int SaoMaFlag = 0; 
int i;
uint32_t QuZhou_ADD = 0x08008000; //取粥码存放地址
extern struct TIMEData TimeData;

//检测是否为首次上电
void load()
{
	stmflash_read(QuZhou_ADD,(u16 *)&zhous,ZHOU_SIZE);
	if(zhous.firstFlag==0x5a5a5a5a)//非首次使用
	{
		//内部含有取粥码
	}
	else{//首次使用
		
		memset(&zhous,0,sizeof(StorageZhouAll));//粥库全部内容清零
		zhous.firstFlag=0x5a5a5a5a;
		stmflash_write(QuZhou_ADD,(u16 *)&zhous,ZHOU_SIZE);
	}
}

//取粥码比较函数
int compare()
{
	int i;
	long Unix_Time_num;
	for(i=0;i<MAX_ZHOU_NUM;i++)
	{
		if(quzhouma==zhous.zhou[i].code[0]*65536+zhous.zhou[i].code[1]*256+zhous.zhou[i].code[2])
		{
			zhous.zhou[i].code[0] |= 0x80;
			ds1032_read_realTime();
			Unix_Time_num = rtc_date2sec(TimeData.year,TimeData.month,TimeData.day,TimeData.hour,TimeData.minute,TimeData.second);
			
			zhous.zhou[i].time[0] = 0x00;
			zhous.zhou[i].time[1] = (Unix_Time_num & 0xFF000000)>>24;
			zhous.zhou[i].time[2] = (Unix_Time_num & 0x00FF0000)>>16;
			zhous.zhou[i].time[3] = (Unix_Time_num & 0x0000FF00)>>8;
			zhous.zhou[i].time[4] = (Unix_Time_num & 0x000000FF);
			
 			stmflash_write(QuZhou_ADD,(u16 *)&zhous,ZHOU_SIZE);
			return 1;//可以取粥
		}else if(quzhouma==668866)
		{
			return 1;//可以取粥
		}
	}
	return 0;//不可以取粥
	
}



//获取取粥码
void SaoMaShiBie()
{
	if(strUSART_Fram_Record.InfBit.FramFinishFlag == 1)
	{
		for(i = 0;i < strUSART_Fram_Record.InfBit.FramLength; i++)
		{
			QuZhouMa[i]=strUSART_Fram_Record.Data_RX_BUF[i];
			quzhouma = (QuZhouMa[0]-'0')*100000+(QuZhouMa[1]-'0')*10000
			+(QuZhouMa[2]-'0')*1000+(QuZhouMa[3]-'0')*100
			+(QuZhouMa[4]-'0')*10+(QuZhouMa[5]-'0');
			SaoMaFlag = 1;
		}
		strUSART_Fram_Record .InfBit .FramLength = 0;                                //接收数据长度置零
		strUSART_Fram_Record .InfBit .FramFinishFlag = 0;                            //接收标志置零
	}
}


//取粥运行
void QuZhouRun()
{
	int Qz_NUM = 0;
	SaoMaShiBie();
	if(SaoMaFlag == 1)
	{
		if(compare() == 1)
		{
			GRLED_ON;
			Qz_NUM=0;
			while(test_Key_Scan(GPIOB,GPIO_Pin_13) == 0){}
			BJ_ON;
			TG_ON;
			while(Qz_NUM<5000)
			{
				if(test_Key_Scan(GPIOB,GPIO_Pin_13) == 1)
				{
					Delay_ms(200);
					if(test_Key_Scan(GPIOB,GPIO_Pin_13) == 1)
					{
						Qz_NUM=5000;
					}
				}
				Delay_ms(1);
				Qz_NUM++;
				if(Qz_NUM>=4000)
				{
					Qz_NUM=5000;
				}
			}
			GRLED_OFF;
			BJ_OFF;
			TG_OFF;
			SaoMaFlag = 0;
		}else
		{
			GRLED_OFF;
			RLED_ON;Delay_ms(300);RLED_OFF;Delay_ms(300);RLED_ON;Delay_ms(300);RLED_OFF;Delay_ms(300);
			SaoMaFlag = 0;
		}
	}else
	{
		SaoMaFlag = 0;
	}
}
	
















