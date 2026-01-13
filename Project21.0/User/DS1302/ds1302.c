#include "ds1302.h"
#include "sys.h"
#include "core_delay.h" 
 
struct TIMEData TimeData;
u8 read_time[7];
 
void ds1302_gpio_init()//RST,SCLK端口初始化
{
GPIO_InitTypeDef GPIO_InitStructure;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8; //PA.8  RST
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.8
GPIO_ResetBits(GPIOA,GPIO_Pin_8); 
 
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0; //PA.0  CLK
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出
GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.0
GPIO_ResetBits(GPIOA,GPIO_Pin_0); 
}
 
void ds1032_DATAOUT_init()//配置双向I/O端口为输出态
{
GPIO_InitTypeDef GPIO_InitStructure;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
 
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1; //PA.1  DATA
GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.1
GPIO_ResetBits(GPIOA,GPIO_Pin_1);
}
 
void ds1032_DATAINPUT_init()//配置双向I/O端口为输入态
{
GPIO_InitTypeDef GPIO_InitStructure;
RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1; //PA.1 DATA
GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.1
}
 
 
void ds1302_write_onebyte(u8 data)//向DS1302发送一字节数据
{
ds1032_DATAOUT_init();
SCLK_L;
int count=0;
for(count=0;count<8;count++)
	{	SCLK_L;
		if(data&0x01)
		{DATA_H;}
		else{DATA_L;}//先准备好数据再发送
		SCLK_H;//拉高时钟线，发送数据
		data>>=1;
	}
}
 
void ds1302_wirte_rig(u8 address,u8 data)//向指定寄存器地址发送数据
{
u8 temp1=address;
u8 temp2=data;
CE_L;SCLK_L;Delay_us(1);
CE_H;Delay_us(2);
ds1302_write_onebyte(temp1);
ds1302_write_onebyte(temp2);
CE_L;SCLK_L;Delay_us(2);
}
 
u8 ds1302_read_rig(u8 address)//从指定地址读取一字节数据
{
u8 temp3=address;
u8 count=0;
u8 return_data=0x00;
CE_L;SCLK_L;Delay_us(3);
CE_H;Delay_us(3);
ds1302_write_onebyte(temp3);
ds1032_DATAINPUT_init();//配置I/O口为输入
Delay_us(2);
for(count=0;count<8;count++)
	{
	Delay_us(2);//使电平持续一段时间
	return_data>>=1;
	SCLK_H;Delay_us(4);//使高电平持续一段时间
	SCLK_L;Delay_us(14);//延时14us后再去读取电压，更加准确
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1))
	{return_data=return_data|0x80;}
	
	}
Delay_us(2);
CE_L;DATA_L;
return return_data;
}

void ds1032_init(u16 year,u8 month,u8 date,u8 hour,u8 min,u8 sec,u8 day)
{
	int years,months,dates,hours,mins,secs;
	years = (year-2000)/10*16+(year-2000)%10;
	months = month/10*16+month%10;
	dates = date/10*16+date%10;
	hours = hour/10*16+hour%10;
	mins = min/10*16+min%10;
	secs = sec/10*16+sec%10;
	
	ds1302_wirte_rig(0x8e,0x00);//关闭写保护
	ds1302_wirte_rig(0x80,secs);//seconds11秒
	ds1302_wirte_rig(0x82,mins);//minutes09分
	ds1302_wirte_rig(0x84,hours);//hours16时
	ds1302_wirte_rig(0x86,dates);//date22日
	ds1302_wirte_rig(0x88,months);//months11月
	ds1302_wirte_rig(0x8a,day);//days星期3
	ds1302_wirte_rig(0x8c,years);//year2023年
	ds1302_wirte_rig(0x8e,0x80);//关闭写保护
}
 
void ds1032_read_time()
{
read_time[0]=ds1302_read_rig(0x81);//读秒
read_time[1]=ds1302_read_rig(0x83);//读分
read_time[2]=ds1302_read_rig(0x85);//读时
read_time[3]=ds1302_read_rig(0x87);//读日
read_time[4]=ds1302_read_rig(0x89);//读月
read_time[5]=ds1302_read_rig(0x8B);//读星期
read_time[6]=ds1302_read_rig(0x8D);//读年
}
 
void ds1032_read_realTime()
{
ds1032_read_time();  //BCD码转换为10进制
TimeData.second=(read_time[0]>>4)*10+(read_time[0]&0x0f);
TimeData.minute=((read_time[1]>>4)&(0x07))*10+(read_time[1]&0x0f);
TimeData.hour=(read_time[2]>>4)*10+(read_time[2]&0x0f);
TimeData.day=(read_time[3]>>4)*10+(read_time[3]&0x0f);
TimeData.month=(read_time[4]>>4)*10+(read_time[4]&0x0f);
TimeData.week=read_time[5];
TimeData.year=(read_time[6]>>4)*10+(read_time[6]&0x0f)+2000;
}
