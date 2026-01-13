#ifndef __RELAY_H
#define __RELAY_H

#include "stm32f10x.h"

//步进电机由A11引脚驱动
#define BJ_GPIO_PIN              GPIO_Pin_11
#define BJ_GPIO_PORT             GPIOA
#define BJ_GPIO_CLK              RCC_APB2Periph_GPIOA

//电推杆由A12引脚驱动
#define TG_GPIO_PIN              GPIO_Pin_12
#define TG_GPIO_PORT             GPIOA
#define TG_GPIO_CLK              RCC_APB2Periph_GPIOA

//语音模块——验证成功由B9引脚驱动
#define OK_GPIO_PIN              GPIO_Pin_9
#define OK_GPIO_PORT             GPIOB
#define OK_GPIO_CLK              RCC_APB2Periph_GPIOA

//语音模块——验证失败由B8引脚驱动
#define ERR_GPIO_PIN              GPIO_Pin_8
#define ERR_GPIO_PORT             GPIOB
#define ERR_GPIO_CLK              RCC_APB2Periph_GPIOB


//绿灯由B15引脚驱动
#define GRLED_GPIO_PIN              GPIO_Pin_15
#define GRLED_GPIO_PORT             GPIOB
#define GRLED_GPIO_CLK              RCC_APB2Periph_GPIOB

//红灯由B14引脚驱动
#define RLED_GPIO_PIN              GPIO_Pin_14
#define RLED_GPIO_PORT             GPIOB
#define RLED_GPIO_CLK              RCC_APB2Periph_GPIOB


//"取粥"按键由B13引脚驱动
#define Relay_Key_PIN               GPIO_Pin_13
#define Relay_Key_PORT              GPIOB
#define Relay_Key_CLK               RCC_APB2Periph_GPIOB

//"返回"按键中断宏定义
#define Relay_Key_IRQ               EXTI9_5_IRQn
#define Relay_Key_IRQHandler        EXTI9_5_IRQHandler

//"返回"按键时钟宏定义
#define Relay_Key_GPIO_APBxClkCmd    RCC_APB2PeriphClockCmd


#define  KEY_ON      1
#define  KEY_OFF     0


#define BJ_toggle               		{BJ_GPIO_PORT->ODR ^= BJ_GPIO_PIN;} 
#define BJ_OFF							{BJ_GPIO_PORT->ODR |= BJ_GPIO_PIN;} 
#define BJ_ON							{BJ_GPIO_PORT->ODR &= ~BJ_GPIO_PIN;} 


#define TG_toggle               		{TG_GPIO_PORT->ODR ^= TG_GPIO_PIN;} 
#define TG_OFF							{TG_GPIO_PORT->ODR |= TG_GPIO_PIN;} 
#define TG_ON							{TG_GPIO_PORT->ODR &= ~TG_GPIO_PIN;} 

#define OK_toggle               		{OK_GPIO_PORT->ODR ^= OK_GPIO_PIN;} 
#define OK_OFF							{OK_GPIO_PORT->ODR |= OK_GPIO_PIN;} 
#define OK_ON							{OK_GPIO_PORT->ODR &= ~OK_GPIO_PIN;} 


#define ERR_toggle               		{ERR_GPIO_PORT->ODR ^= ERR_GPIO_PIN;} 
#define ERR_OFF							{ERR_GPIO_PORT->ODR |= ERR_GPIO_PIN;} 
#define ERR_ON							{ERR_GPIO_PORT->ODR &= ~ERR_GPIO_PIN;} 



#define GRLED_toggle               		{GRLED_GPIO_PORT->ODR ^= GRLED_GPIO_PIN;} 
#define GRLED_OFF						{GRLED_GPIO_PORT->ODR |= GRLED_GPIO_PIN;} 
#define GRLED_ON						{GRLED_GPIO_PORT->ODR &= ~GRLED_GPIO_PIN;} 


#define RLED_toggle               		{RLED_GPIO_PORT->ODR ^= RLED_GPIO_PIN;} 
#define RLED_OFF						{RLED_GPIO_PORT->ODR |= RLED_GPIO_PIN;} 
#define RLED_ON							{RLED_GPIO_PORT->ODR &= ~RLED_GPIO_PIN;} 








void Relay_Config(void);
void test_Key_Config(void);//"返回"按键
uint8_t test_Key_Scan(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void EXTI_Key_Config(void);

#endif

