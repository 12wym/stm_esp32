#ifndef __TIMER_DRIVER_H__
#define __TIMER_DRIVER_H__

#include "initial_driver.h"
#include "stm32f1xx_hal_tim.h"
#include "stm32f1xx_hal_tim_ex.h"

/*
	psc : 预分频系数
	arr :重转载值
*/

/* 通用定时器 定义 */
/* TIMX 中断定义 
 * 默认是针对TIM2~TIM5, TIM12~TIM17.
 * 注意: 通过修改这4个宏定义,可以支持TIM1~TIM17任意一个定时器.
 */

#define TIMX_INT                       TIM3
#define TIMX_INT_IRQn                  TIM3_IRQn
#define TIMX_INT_IRQHandler            TIM3_IRQHandler
#define TIMX_CLK_ENABLE();             __HAL_RCC_TIM3_CLK_ENABLE();/* TIM3 时钟使能 */

#define ADC_MAX			3000
#define ADC_MIN			1000

extern uint16_t ADC_TIM_VALUE[6];//ADC采集值
extern uint16_t time_total_cnt;//定时器总计数cnt
extern uint16_t time_set_cnt;//定时器按照esp32发来的精度的计数cnt
extern int interrupt_flag;//接收到STM32发送来的数据后按照固定频次进行ADC采集标志
extern int test_time_start;

void ADC_Getvalue(void);
void TIM3_INT_IRQHandler(void);
void Tim3_Init(uint16_t arr);
int check_value(uint16_t value);
int status_value(uint16_t bit_values, uint16_t size);
	
#endif

