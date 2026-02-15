#include "timer_driver.h"
#include "stdlib.h"
#include "initial_driver.h"





TIM_HandleTypeDef Timer_InitStruct;  //定时器x句柄

uint16_t ADC_TIM_VALUE[6];//ADC采集值
int interrupt_flag;//接收到STM32发送来的数据后按照固定频次进行ADC采集标志
uint16_t time_total_cnt;//定时器总计数cnt
uint16_t flip_cnt;//定时器控制ADC计数cnt
uint16_t time_set_cnt;//定时器按照esp32发来的精度的计数cnt
int test_time_start = 0;
/**
 * @brief       通用定时器TIMX定时中断初始化函数
 * @note
 *              通用定时器的时钟来自APB1,当PPRE1 ≥ 2分频的时候
 *              通用定时器的时钟为APB1时钟的2倍, 而APB1为36M, 所以定时器时钟 = 72Mhz
 *              定时器溢出时间计算方法: Tout = ((arr + 1) * (psc + 1)) / Ft us.
 *              Ft=定时器工作频率,单位:Mhz
 *
 * @param       arr: 自动重装值。
 * @param       psc: 时钟预分频数
 * @retval      无
 */
void Tim3_Init(uint16_t arr)  //“arr”ms执行一次中断
{
    TIMX_CLK_ENABLE();/* 使能TIMX时钟 */

	  arr = 1000 * arr - 1;
    Timer_InitStruct.Instance = TIMX_INT;                    /* 通用定时器x */
    Timer_InitStruct.Init.Period    = arr;                   /* 自动装载值 */
    Timer_InitStruct.Init.Prescaler = 72 - 1;                /* 预分频系数 */
    Timer_InitStruct.Init.CounterMode = TIM_COUNTERMODE_UP;  /* 递增计数模式 */
    HAL_TIM_Base_Init(&Timer_InitStruct);
    HAL_NVIC_SetPriority(TIMX_INT_IRQn, 0, 1);           /* 设置中断优先级，抢占优先级1，子优先级3 */
    HAL_NVIC_EnableIRQ(TIMX_INT_IRQn);                   /* 开启ITMx中断 */
    HAL_TIM_Base_Start_IT(&Timer_InitStruct);            /* 使能定时器x和定时器x更新中断 */
}

/**
 * @brief       定时器中断服务函数
 * @param       无
 * @retval      无
 */
void TIMX_INT_IRQHandler(void)
{
	 if(__HAL_TIM_GET_FLAG(&Timer_InitStruct, TIM_FLAG_UPDATE) != RESET)
    {
       
			if(test_time_start)
			{
        timer_cnt++;

        // 等待两三秒后发送数据
        if(timer_cnt >= 2000) // 假设定时器周期为 1ms，2000 表示 2 秒
        {
            generate_random_flag = 1;  // 只设置标志
            
            timer_cnt = 0;
        }
			}
        // 显示随机时间
       
            
    }

        __HAL_TIM_CLEAR_IT(&Timer_InitStruct, TIM_IT_UPDATE);
}

//对ADC采集数据进行1,0判断
int check_value(uint16_t value)
{
	if(value > ADC_MAX)
		return 1;
	else if(value < ADC_MIN)
		return 0;
	return -1;
}
/**
 * @description: 将ADC采集数据与预设状态进行对比，正确为1，错误为0 从chanel1-6依次进行判断
 * @param {uint16_t} bit_values 指定的ADC采集数据
 * @param {uint16_t} size ADC通道数
 * @return {*}
 */
int status_value(uint16_t bit_values, uint16_t size)
{
	uint16_t bit;
	uint16_t expected;
	for(uint16_t i = 0;i < size;i++)
	{
		bit = (bit_values >> i) & 1;
		expected = check_value(ADC_TIM_VALUE[i]);
		if(bit != expected)
			return 0;
	}
	return 2;
}
//定时器中断函数里的执行函数 定时采集ADC数据
void ADC_Getvalue(void)
{
	ADC_TIM_VALUE[0] = adc_get_result(ADC_CHANNEL_1);
	ADC_TIM_VALUE[1] = adc_get_result(ADC_CHANNEL_2);
	ADC_TIM_VALUE[2] = adc_get_result(ADC_CHANNEL_3);
	ADC_TIM_VALUE[3] = adc_get_result(ADC_CHANNEL_4);
	ADC_TIM_VALUE[4] = adc_get_result(ADC_CHANNEL_5);
	ADC_TIM_VALUE[5] = adc_get_result(ADC_CHANNEL_6);
//	i++;
//	if(i>50)
//  { i = 0;
//	  KJ1_Flip;KJ2_Flip;KJ3_Flip;
//	  KJ4_Flip;KJ5_Flip;KJ6_Flip;
//	  KJ7_Flip;KJ8_Flip;KJ9_Flip;
//	}
}

