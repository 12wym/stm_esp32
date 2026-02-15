#include "key_driver.h"

/*当急停按下时，状态机停运*/
/*引脚分配
* 急停按键  —> PA8
* 按键指示灯—> PA7
*/

uint8_t KEY1_Val = 0;
uint8_t KEY2_Val = 0;
int start_flag = 0;//急停标志位

void KEY_Init(void) 
{
	GPIO_InitTypeDef GPIO_InitStruct;
	
	/*按键指示灯-设置参数*/
	LED_CLK_ENABLE();
	GPIO_InitStruct.Pin  = LED_PIN;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(LED_GROUP, &GPIO_InitStruct);
	
	
	// 使能 SYSCFG 时钟，因为要配置外部中断
  __HAL_RCC_AFIO_CLK_ENABLE(); 
	/*急停按键-设置参数-外部中断边沿触发*/
	KEY_CLK_ENABLE();
	GPIO_InitStruct.Pin = KEY_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(KEY_GROUP, &GPIO_InitStruct);
	HAL_NVIC_SetPriority(EXTI9_5_IRQn,0,0);//外部中断分组
	HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);     //外部中断使能
}

//外部中断处理函数
void EXTI9_5_IRQHandler(void)
{
    HAL_GPIO_EXTI_IRQHandler(KEY_PIN);
}
//外部中断回调函数
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == KEY_PIN)
	{
	  HAL_Delay(10);//10ms消抖
		if(KEY_Read == GPIO_PIN_RESET)
		{
			start_flag = 1;
		}
	}
}



