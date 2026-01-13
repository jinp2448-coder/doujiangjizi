#ifndef __MESSAGE_H
#define __MESSAGE_H
#include "stdint.h"
#include "rtc.h"
#include "bsp_esp8266.h"
#include "fun.h"

extern uint8_t HeartFlag,GetFlag,TimeFlag;
extern uint32_t QuZhou_ADD ; //取粥码存放地址
extern StorageZhouAll zhous;
extern StorageZhouAll zhous_read;
void Message_Receive(uint8_t *frame,int recv_len,int16_t Id);	//报文解析

int  Message_Send(void); // 报文回复

#endif //__MESSAGE_H

