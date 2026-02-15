
#include "initial_driver.h"
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"

int ret;

int main(void)
{
  HAL_Init();                             /* 初始化HAL库 */
  sys_stm32_clock_init(RCC_PLL_MUL9);     /* 设置时钟, 72Mhz */
  delay_init(72);                         /* 延时初始化 */
  usart_init(115200);                     /* 串口初始化 */
  Initial_prepheral();      							/* 外设初始化 */
	KJ_feedback();
	KJ_control();
	
  while(1)
  {
//		status_value(ADC_INON,ADC_CHANNEL_SIZE);
			//按键按下
			if(start_flag) TASK_next_status = TASK0_STOP;
			TASK_now_status = TASK_next_status;
			switch(TASK_now_status)
			{
				case TASK0_STOP:{//急停状态
					//printf("in stop\r\n");
					LED_ON;
					case0_run();
					if(KEY_Read == GPIO_PIN_SET)//松开按键
					{
						case0_clear_flag();
						LED_OFF;
					}
				}break;
				case TASK1_IDLE:{//检查当前ADC和继电器初始状态是否正常
					if(KEY_Read == GPIO_PIN_SET)//松开按键
					{
						case1_run();
						//printf("case1_run\r\n");
					}
				}break;
				case TASK2_RUN:{
//					TASK_SMALL_next_stauts = TASK20_IDLE;
					case2_run();
				}break;
				case TASK3_TX:{
					//printf("main time_total_cnt:%u",time_total_cnt);
					custom_tx_send(5);
					TASK_next_status = TASK2_RUN;
				}break;
				case TASK4_FAULT:{
					case4_run();
				}break;
				default:
					printf("default status\r\n");
					TASK_next_status = TASK_next_status;
					break;
			}
		}
}


