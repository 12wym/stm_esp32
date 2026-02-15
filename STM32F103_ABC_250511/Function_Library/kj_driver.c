#include "kj_driver.h"

/*KJ:继电器英文缩写*/
/*引脚分配
* 继电器1【合闸A1】—> PB1
* 继电器2【合闸B1】—> PB0
* 继电器3【合闸C1】—> PB9
* 继电器4【跳闸A1】—> PB8
* 继电器5【跳闸B1】—> PB7
* 继电器6【跳闸C1】—> PB6
* 继电器7【跳闸A2】—> PB5
* 继电器8【跳闸B2】—> PB4
* 继电器9【跳闸C2】—> PB3
*/
uint8_t all_tx_buf[USART_REC_LEN];
int row,col;
int all_row,all_col;

KJ_STATUS KJ_current_status,KJ_next_status;
const KJ_STATUS status_array[3][7] = {
		{STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD},
    {STATUS_HEAD,STATUS11, STATUS12, STATUS13, STATUS14, STATUS15, STATUS16},
    {STATUS_HEAD,STATUS21, STATUS22, STATUS23, STATUS24, STATUS25, STATUS26}
};

const KJ_STATUS all_status_array[3][7] = {
		{STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD,STATUS_HEAD},
    {STATUS_HEAD,STATUS11, STATUS12, STATUS13, STATUS14, STATUS15, STATUS16},
    {STATUS_HEAD,STATUS21, STATUS22, STATUS23, STATUS24, STATUS25, STATUS26}
};

void KJ_Init(void)
{
	  /*定义结构体*/
		GPIO_InitTypeDef GPIO_InitStruct;
		/*使能继电器时钟*/
		KJ_CLK_ENABLE();
	  /*使能GPIO复用时钟*/
    __HAL_RCC_AFIO_CLK_ENABLE();
		/*禁用JTAG调试接口，释放PB3和PB4引脚*/
	  __HAL_AFIO_REMAP_SWJ_NOJTAG();
		/*设置参数*/
		GPIO_InitStruct.Pin  = KJ1_PIN|KJ2_PIN|KJ3_PIN|KJ4_PIN|KJ5_PIN|KJ6_PIN|KJ7_PIN|KJ8_PIN|KJ9_PIN;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
		HAL_GPIO_Init(KJ_GROUP, &GPIO_InitStruct);
	  /*关闭全部继电器*/
	  KJ_ALL_CLOSE();
}
/**
 * @brief       初始化LED相关IO口, 并使能时钟
 * @param       无
 * @retval      无
 */

void KJ_Test(void)
{
  KJ1_Flip;KJ2_Flip;KJ3_Flip;
	KJ4_Flip;KJ5_Flip;KJ6_Flip;
	KJ7_Flip;KJ8_Flip;KJ9_Flip;
	HAL_Delay(500);
}
//继电器全开启
void KJ_ALL_OPEN(void)
{
  KJ1_ON; KJ2_ON; KJ3_ON;
	KJ4_ON; KJ5_ON; KJ6_ON;
	KJ7_ON; KJ8_ON; KJ9_ON;
}
//继电器全关闭
void KJ_ALL_CLOSE(void)
{
  KJ1_OFF; KJ2_OFF; KJ3_OFF;
	KJ4_OFF; KJ5_OFF; KJ6_OFF;
	KJ7_OFF; KJ8_OFF; KJ9_OFF;
}
//继电器状态轮转
void KJ_feedback(void)
{
	//KJ_next_status = status_array[g_usart_rx_buf[0]][g_usart_rx_buf[0]];
	if(g_usart_rx_buf[2] != 0 && g_usart_rx_buf[3] != 0)
	{
		row = (g_usart_rx_buf[2] - 145);
		col = g_usart_rx_buf[3];
		//printf("[1]:%d,[2]:%d",row, col);
		if(status_array[row][col] > STATUS_HEAD && status_array[row][col] < STATUS_TAIL && row < 3 && row >= 0 && col >= 0 && col < 7)//接收是否正确
		{
			//printf("in next\r\n");
			KJ_next_status = status_array[(g_usart_rx_buf[2] - 145)][g_usart_rx_buf[3]];
		}
		else 
		{
			//printf("in KJ stay\r\n");
			KJ_next_status = KJ_next_status;
		}
			//KJ_next_status = status_array[(g_usart_rx_buf[0] - 145)][(g_usart_rx_buf[0] - 145)];
	}
}
/**
 * @description: 遍历所有继电器状态，结束时跳转到发送结束标志数据
 * @return {*}
 */
void all_detection(void)
{
	//ADC_Getvalue();//调试注释掉使用要放出来
	for(all_row = 1;all_row < 3;all_row++)
	{
		for(all_col = 1;all_col < 7;all_col++)
		{
			//ADC_Getvalue();
			if(start_flag)
			{
				TASK_next_status = TASK0_STOP;
				TASK_SMALL_next_stauts = TASK20_IDLE;
				time_start_flag = 0;
				break;
			}
			KJ_next_status = all_status_array[all_row][all_col];
			KJ_control();
			test_time_start = 1;
			flip_start_flag = 1;
			case24_all();
			if(KJ_next_status == STATUS26)
			{
				time_start_flag = 0;
				flip_start_flag = 0;
				ADC_now_value = 0;
				ADC_last_value = 1;
				ADC_flip_ret = 0;
				//all_tx_send();
				TASK_SMALL_next_stauts = TASK25_FINAL;
			}
			KJ_next_status = all_status_array[0][0];
			KJ_control();
			delay_ms(7000);
		}
	}
}
//继电器通过轮转状态进行控制
int KJ_control(void)
{
	KJ_current_status = KJ_next_status;
	switch(KJ_current_status)
	{
		case STATUS11:
			KJ1_OFF;KJ2_ON;KJ3_ON;KJ4_ON;KJ5_OFF;KJ6_OFF;KJ7_OFF;KJ8_OFF;KJ9_OFF;//234	
			return 11;
			//break;
		case STATUS12:
			KJ1_ON;KJ2_OFF;KJ3_ON;KJ4_OFF;KJ5_ON;KJ6_OFF;KJ7_OFF;KJ8_OFF;KJ9_OFF;//135
			return 12;
			//break;
		case STATUS13:
			KJ1_ON;KJ2_ON;KJ3_OFF;KJ4_OFF;KJ5_OFF;KJ6_ON;KJ7_OFF;KJ8_OFF;KJ9_OFF;//126		
			return 13;
			//break;
		case STATUS14:
			KJ1_OFF;KJ2_OFF;KJ3_ON;KJ4_ON;KJ5_ON;KJ6_OFF;KJ7_OFF;KJ8_OFF;KJ9_OFF;//345
			return 14;
			//break;
		case STATUS15:
			KJ1_ON;KJ2_OFF;KJ3_OFF;KJ4_OFF;KJ5_ON;KJ6_ON;KJ7_OFF;KJ8_OFF;KJ9_OFF;//156
			return 15;
			//break;
		case STATUS16:
			KJ1_OFF;KJ2_ON;KJ3_OFF;KJ4_ON;KJ5_OFF;KJ6_ON;KJ7_OFF;KJ8_OFF;KJ9_OFF;//246
			return 16;
			//break;
		case STATUS21:
			KJ1_OFF;KJ2_ON;KJ3_ON;KJ4_OFF;KJ5_OFF;KJ6_OFF;KJ7_ON;KJ8_OFF;KJ9_OFF;//237
			return 21;
			//break;
		case STATUS22:
			KJ1_ON;KJ2_OFF;KJ3_ON;KJ4_OFF;KJ5_OFF;KJ6_OFF;KJ7_OFF;KJ8_ON;KJ9_OFF;//138
			return 22;
			//break;
		case STATUS23:
			KJ1_ON;KJ2_ON;KJ3_OFF;KJ4_OFF;KJ5_OFF;KJ6_OFF;KJ7_OFF;KJ8_OFF;KJ9_ON;//129
			return 23;
			//break;
		case STATUS24:
			KJ1_OFF;KJ2_OFF;KJ3_ON;KJ4_OFF;KJ5_OFF;KJ6_OFF;KJ7_ON;KJ8_ON;KJ9_OFF;//378
			return 24;
			//break;
		case STATUS25:
			KJ1_ON;KJ2_OFF;KJ3_OFF;KJ4_OFF;KJ5_OFF;KJ6_OFF;KJ7_OFF;KJ8_ON;KJ9_ON;//189
			return 25;
			//break;
		case STATUS26:
			KJ1_OFF;KJ2_ON;KJ3_OFF;KJ4_OFF;KJ5_OFF;KJ6_OFF;KJ7_ON;KJ8_OFF;KJ9_ON;//279
			return 26;
			//break;
		default:
			KJ1_OFF;KJ2_OFF;KJ3_OFF;KJ4_OFF;KJ5_OFF;KJ6_OFF;KJ7_OFF;KJ8_OFF;KJ9_OFF;//DEFAULT
			return 0;
	}
}
