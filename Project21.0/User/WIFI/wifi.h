#ifndef __WIFI_H
#define __WIFI_H

#include "stm32f10x.h"

/********************************** 用户需要设置的参数**********************************/
//#define      macUser_ESP8266_ApSsid                       "yx_303"                //要连接的热点的名称
//#define      macUser_ESP8266_ApPwd                        "qwer1234"           //要连接的热点的密钥


#define      macUser_ESP8266_ApSsid                       "yx_303"                //要连接的热点的名称
#define      macUser_ESP8266_ApPwd                        "qwer1234"           //要连接的热点的密钥

#define      macUser_ESP8266_TcpServer_IP                 "192.168.7.251"      //要连接的服务器的 IP
#define      macUser_ESP8266_TcpServer_Port               "8080"               //要连接的服务器的端口

//#define      macUser_ESP8266_TcpServer_IP                 "192.168.6.40"      //要连接的服务器的 IP
//#define      macUser_ESP8266_TcpServer_Port               "8080"               //要连接的服务器的端口
extern volatile uint8_t ucTcpClosedFlag;


void ESP8266_StaTcpClient_Unvarnish_ConfigTest(void);
void ESP8266_CheckRecvDataTest(void);

#endif //__WIFI_H
