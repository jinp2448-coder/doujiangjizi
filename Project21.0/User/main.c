#include "stm32f10x.h"
#include "relay.h"
#include "bsp_usart.h"
#include "bsp_esp8266.h"
#include "wifi.h"
#include "bsp_dht11.h"
#include "bsp_SysTick.h"
#include "core_delay.h"  
#include "delay.h" 
#include "ds1302.h"
#include "fun.h"
#include "bsp_internal_flash.h" 
#include "time.h"
#include "rtc.h"
#include "fun.h"
#include "message.h"////最新添加的逻辑用来快速7.30后监快速刷新。




#define FLASH_SAVE_ADDR     0X08008000      /* 设置FLASH 保存地址(必须为偶数，且其值要大于本代码所占用FLASH的大小 + 0X08000000) */

extern _calendar_obj calendar;  
extern int SaoMaFlag; 
int test = 0;
int Led_Num	= 0;
int main(void)
{
	delay_init();//延时初始化
	SysTick_Init();//时钟初始化
	CPU_TS_TmrInit(); //配置精确延时函数
	USART1_Config (); 	//串口配置
	Relay_Config();//输出配置
	BJ_OFF;TG_OFF;OK_OFF;ERR_OFF;GRLED_OFF;RLED_OFF;
	test_Key_Config();//输入配置
	ds1302_gpio_init();//时钟芯片管脚初始化	
	ESP8266_Init();//esp8266初始化
	ESP8266_StaTcpClient_Unvarnish_ConfigTest();//wifi连接配置
	BJ_ON;
	delay_ms(3000);
	BJ_OFF;
	load();//检测是否首次上电
	printf("system ready!");
	while(1)
	{ 
				
		uint32_t last_poll_tick = 0; // 上次轮询
    uint8_t is_peak_time = 0;    // ?????
		GetFlag = 1;////////上电后主动请求一次触发取周报文
		
		if(Led_Num<=120&&SaoMaFlag==0)
		{	
			Led_Num++;
		}else
		{
			GRLED_toggle;
			Led_Num=0;
		}
		ESP8266_CheckRecvDataTest(); //收到远程指令并处理
		Delay_ms(3);
		QuZhouRun();//收到扫码信号处理
		Delay_ms(3);   	

	}
}

