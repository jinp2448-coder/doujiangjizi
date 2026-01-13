#include "relay.h"
#include "core_delay.h"

 /**
  * @brief  NVIC配置函数
  * @param  无
	* @retval 无
  */
static void NVIC_configuration(void)
{
  NVIC_InitTypeDef NVIC_InitStructure;
  /* 嵌套向量中断控制器组选择 */
  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
  /* 配置USART为中断源 */
  NVIC_InitStructure.NVIC_IRQChannel = Relay_Key_IRQ;
  /* 抢断优先级*/
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
  /* 子优先级 */
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
  /* 使能中断 */
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  /* 初始化配置NVIC */
  NVIC_Init(&NVIC_InitStructure);
}
 /**
  * @brief  继电器按键中断配置函数
  * @param  无
	* @retval 无
  */
void EXTI_Key_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	RCC_APB2PeriphClockCmd(Relay_Key_CLK, ENABLE);
	NVIC_configuration();
	
	GPIO_InitStruct.GPIO_Pin = Relay_Key_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//上拉输入
	
	GPIO_Init(Relay_Key_PORT, &GPIO_InitStruct);
	
}
 /**
  * @brief  继电器配置函数
  * @param  无
	* @retval 无
  */
void Relay_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(BJ_GPIO_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(ERR_GPIO_CLK, ENABLE);
//	RCC_APB2PeriphClockCmd(RLED_GPIO_CLK, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = BJ_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(BJ_GPIO_PORT, &GPIO_InitStruct);	
	
	GPIO_InitStruct.GPIO_Pin = TG_GPIO_PIN;
	GPIO_Init(TG_GPIO_PORT, &GPIO_InitStruct);	

	GPIO_InitStruct.GPIO_Pin = OK_GPIO_PIN;
	GPIO_Init(OK_GPIO_PORT, &GPIO_InitStruct);	

	GPIO_InitStruct.GPIO_Pin = ERR_GPIO_PIN;
	GPIO_Init(ERR_GPIO_PORT, &GPIO_InitStruct);	

	GPIO_InitStruct.GPIO_Pin = GRLED_GPIO_PIN;
	GPIO_Init(GRLED_GPIO_PORT, &GPIO_InitStruct);	

	GPIO_InitStruct.GPIO_Pin = RLED_GPIO_PIN;                                             	      
	GPIO_Init(RLED_GPIO_PORT, &GPIO_InitStruct);	
}
 /**
  * @brief  继电器按键配置函数
  * @param  无
	* @retval 无
  */
void test_Key_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(Relay_Key_CLK, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = Relay_Key_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU ;
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);	
}

 /**
  * @brief  while循环内扫描按键(调试继电器时使用,后续将按键更改为中断方式)
  * @param  无
	* @retval KEY_ON:按键按下
						KEY_OFF:按键未按下
  */
uint8_t test_Key_Scan(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	if(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON)
	{
		Delay_us(1000);//消抖
		if (GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON)
		{
			while(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON){};//松手检测
			return KEY_ON;
		}
		else return KEY_OFF;
	}
	else return KEY_OFF;
}
