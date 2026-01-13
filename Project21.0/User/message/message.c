#include "stm32f10x.h"
#include "message.h"
#include "string.h"
#include "bsp_internal_flash.h" 
#include "ds1302.h"


char DS[]={0xeb,0x90,0x00,0x07,0x00,0x01,0x25,0x02,0x2F}; //对时回报文
char QZ[]={0xeb,0x90,0x00,0x07,0x00,0x01,0x25,0x01,0x2E}; //取粥库回报文
char XT[1024];//心跳回报文
uint8_t HeartFlag=0,GetFlag=0,TimeFlag=0;


void Message_Receive(uint8_t *frame,int recv_len,int16_t Id)
{
	u8 checknum=0;//校验和
	int16_t data_len = 0;
	u8 Date[8];//有效日期
	uint32_t UNIX_Sec = 0;//对时发送的秒数
	int i=0,j=0,k=0,a=0;//for循环用
	checknum=0;
	for(i=2;i<recv_len-1;i++)
	{
		checknum= checknum + frame[i];
	}
	if(checknum==frame[recv_len-1])
	{
		if(frame[0]==0xeb && frame[1]==0x90)
		{
			data_len=data_len+frame[2];
			data_len<<=8;
			data_len=data_len+frame[3];	
			if(data_len==recv_len-2)
			{
				if(frame[5]==Id)
				{
					if(frame[6]==0x25&& frame[7]==0)
					{
						HeartFlag=1;
					}else if(frame[6]==0x25&& frame[7]==1)
					{
						
						if(frame[8]==0x00)
						{
							GetFlag=1;
						}else if(frame[8]==0x01)
						{
							memcpy(&frame[9],&Date[0],8);
							k=17;
							zhous.zhou_num = (recv_len-18)/3;
							for(j=0;j<zhous.zhou_num;j++)
							{	
								zhous.zhou[j].code[0] = frame[k];
								zhous.zhou[j].code[1] = frame[k+1];
								zhous.zhou[j].code[2] = frame[k+2];
								k=k+3;
							}
							
							stmflash_write(QuZhou_ADD,(u16 *)&zhous,ZHOU_SIZE);
							GetFlag=1;
						}
					}
					else if(frame[6]==0x25&& frame[7]==2)
					{
						UNIX_Sec = 0;
						for(a=9;a<13;a++)
						{
							UNIX_Sec<<=8; 
							UNIX_Sec=UNIX_Sec+frame[a];							
						}
						rtc_get_time(UNIX_Sec);
						ds1032_init(calendar.year,calendar.month,calendar.date,calendar.hour,calendar.min,calendar.sec,calendar.week);//时钟重新设定时间  	
						TimeFlag =1;
					}
				}
			}
		}
	}
}

int Message_Send()
{
	int i=0,j=0,k=0,q=0;
	int BW_num =9;//心跳回复报文数组起始位置
	int Data_Length;//报文长度
	char Data_Check_sum;//校验和
	if(HeartFlag)
	{
		XT[0]= 0xeb;XT[1]= 0x90;XT[4]= 0x00;XT[5]= 0x01;XT[6]= 0x25;XT[7]= 0x00;XT[8]= 0x01;
		stmflash_read(QuZhou_ADD,(u16 *)&zhous_read,ZHOU_SIZE);
		
		BW_num =9;
		
		for(j=0;j<zhous_read.zhou_num;j++)
		{
			XT[BW_num] = zhous_read.zhou[j].code[0];
			XT[BW_num+1] = zhous_read.zhou[j].code[1];
			XT[BW_num+2] = zhous_read.zhou[j].code[2];
			XT[BW_num+3] = zhous_read.zhou[j].time[0];
			XT[BW_num+4] = zhous_read.zhou[j].time[1];
			XT[BW_num+5] = zhous_read.zhou[j].time[2];
			XT[BW_num+6] = zhous_read.zhou[j].time[3];
			XT[BW_num+7] = zhous_read.zhou[j].time[4];
			BW_num=BW_num+8;
		}
		Data_Length = 8 + (zhous_read.zhou_num*8);
		XT[2]=(Data_Length&0xff00)>>8;
		XT[3]=(Data_Length&0x00ff);
		Data_Check_sum = 0;
		for(k=2;k<Data_Length+1;k++)
		{
			Data_Check_sum = XT[k]+Data_Check_sum;
		}
		XT[Data_Length+1] = Data_Check_sum;
		
		for(q = 0;q < Data_Length+2; q++)
		{
		   USART_SendData( USART3 ,XT[q]); //转发给ESP82636
		   while(USART_GetFlagStatus(USART3,USART_FLAG_TC)==RESET){}      //等待发送完成
		}
		
		HeartFlag = 0;
		return 1;		
	}else if(GetFlag)
	{
		 for(i = 0;i < 9; i++)
		{
		   USART_SendData( USART3 ,QZ[i]); //转发给ESP82636
		   while(USART_GetFlagStatus(USART3,USART_FLAG_TC)==RESET){}      //等待发送完成
		}
		GetFlag = 0;
		return 1;
		
	}else if(TimeFlag)
	{
		
		 for(i = 0;i < 9; i++)
		{
		   USART_SendData( USART3 ,DS[i]); //转发给ESP82636
		   while(USART_GetFlagStatus(USART3,USART_FLAG_TC)==RESET){}      //等待发送完成
		}
		TimeFlag = 0;
		return 1;
	}
	return 1;
}



	
