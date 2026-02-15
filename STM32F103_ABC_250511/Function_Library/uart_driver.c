#include "uart_driver.h"
#include <string.h>

uint8_t tx_buf[100];//发送缓冲区
uint8_t connect_get_data[6] = {0xAA,0x90,0x45,0x53,0x50,0xBB};//初始化阶段 ESP发给STM的信息
uint8_t connect_send_data[6] = {0xAA,0x90,0x53,0x54,0x4D,0xBB};//初始化阶段 STM应该发给ESP的信息
int all_cycle_cnt;

//extern uint16_t time_total_cnt;//定时器计数cnt

void uart_clear(void)
{
	time_total_cnt = 0;
	time_set_cnt = 0;
}

/**
 * @description: 初始数据对比发送
 * @return {*}
 */
void init_tx_send(void)
{
	while(!g_usart_rx_sta)
	{
//		LED_ON;
		//LED_Flip;
	}
	if(g_usart_rx_sta)
	{
		if(memcmp(g_usart_rx_buf, connect_get_data, 6) == 0)
			HAL_UART_Transmit(&g_uart1_handle,connect_send_data,6,10);
		for(int i = 0;i < rx_cnt;i++)
		{
			//printf("g_usart_rx_buf[%d]:%x\n",i,g_usart_rx_buf[i]);
			g_usart_rx_buf[i] = 0;
		}
		rx_cnt = 0;
		g_usart_rx_sta = 0;
	}
}

/**
 * @description: 将接收到的数据发送出去
 * @return {*}
 */
void tx_send(void)
{
	if(g_usart_rx_sta)
		{
			HAL_UART_Transmit(&g_uart1_handle,g_usart_rx_buf,rx_cnt,10);
			for(int i = 0;i < rx_cnt;i++)
			{
				//printf("g_usart_rx_buf[%d]:%x\n",i,g_usart_rx_buf[i]);
				g_usart_rx_buf[i] = 0;
			}
			rx_cnt = 0;
			g_usart_rx_sta = 0;
		}
}

/**
 * @description: 将自定义的数据发送出去
 * @return {*}
 */
void custom_tx_send(uint8_t tx_cnt)
{
	flip_start_flag = 0;
//	if(tx_cnt > 4){
		tx_buf[0] = 0xAA;
		tx_buf[1] = g_usart_rx_buf[2];//功能码
		tx_buf[2] = g_usart_rx_buf[3];//列数
		//printf("custom time_total_cnt:%u",time_total_cnt);
		tx_buf[3] = ((time_set_cnt - 10) * interrupt_time) >> 8 & 0xFF;
		tx_buf[4] = ((time_set_cnt - 10) * interrupt_time) & 0xFF;//g_usart_rx_buf[i];
		tx_buf[tx_cnt] = 0xBB;
		HAL_UART_Transmit(&g_uart1_handle,tx_buf,(tx_cnt+1),10);
//	}
	for(int i = 0;i < (tx_cnt + 1);i++)
	{
		tx_buf[i] = 0;
		ADC_TIM_VALUE[i] = 0;
	}
	tx_cnt = 0;
//	time_total_cnt = 0;
//	time_set_cnt = 0;
	uart_clear();
	ADC_now_value = 0;
	ADC_last_value = 1;
}

/**
 * @description: 急停数据发送出去
 * @return {*}
 */
void KJ_tx_send(void)
{
		tx_buf[0] = 0xAA;
		tx_buf[1] = 0x53;
		tx_buf[2] = 0x53;
		tx_buf[3] = 0x4F;
		tx_buf[4] = 0x50;
//		for(int i = 0;i < KJ_CNT;i++)
//		{
//			tx_buf[i + 1] = check_value(ADC_TIM_VALUE[i]);
//		}
		tx_buf[5] = 0xBB;
		HAL_UART_Transmit(&g_uart1_handle,tx_buf,6,10);
		for(int i = 0;i < 6;i++)
		{
			//printf("g_usart_rx_buf[%d]:%x\n",i,g_usart_rx_buf[i]);
			tx_buf[i] = 0;
			ADC_TIM_VALUE[i] = 0;
		}
//		time_total_cnt = 0;
//		time_set_cnt = 0;
		uart_clear();
		all_cycle_cnt = 0;
}
/**
 * @description: 全检测发送数据
 * @return {*}
 */
void all_tx_send(void)
{
	++all_cycle_cnt;
	tx_buf[0] = 0xAA;
	tx_buf[1] = 0x91;
	tx_buf[2] = all_cycle_cnt;
	//printf("all_cycle_cnt:0x%x",all_cycle_cnt);
	//printf("custom time_total_cnt:%u",time_total_cnt);
	if(all_cycle_cnt == 12)
		time_set_cnt = time_set_cnt + 0;
	else
		time_set_cnt = time_set_cnt;
	tx_buf[3] = ((time_set_cnt - 10) * interrupt_time) >> 8 & 0xFF;
	tx_buf[4] = ((time_set_cnt - 10) * interrupt_time) & 0xFF;
	tx_buf[5] = 0xBB;
	HAL_UART_Transmit(&g_uart1_handle,tx_buf,6,10);
	for(int i = 0;i < 6;i++)
	{
		tx_buf[i] = 0;
		ADC_TIM_VALUE[i] = 0;
	}
//	time_total_cnt = 0;
//	time_set_cnt = 0;
	uart_clear();
	if(all_cycle_cnt == 12)
	{
		all_cycle_cnt = 0;
	}
}
/**
 * @description: 全检测结束发送结束标志数据
 * @return {*}
 */
void all_final_tx_send(void)
{
	tx_buf[0] = 0xAA;
	tx_buf[1] = 0x91;
	tx_buf[2] = 13;
	tx_buf[3] = ((time_set_cnt - 10) * interrupt_time) >> 8 & 0xFF;
	tx_buf[4] = ((time_set_cnt - 10) * interrupt_time) & 0xFF;
	tx_buf[5] = 0xBB;
	HAL_UART_Transmit(&g_uart1_handle,tx_buf,6,10);
	for(int i = 0;i < 6;i++)
	{
		tx_buf[i] = 0;
		ADC_TIM_VALUE[i] = 0;
	}
//	time_total_cnt = 0;
//	time_set_cnt = 0;
	uart_clear();
	interrupt_flag = 0;
	ADC_now_value = 0;
	ADC_last_value = 1;
}
