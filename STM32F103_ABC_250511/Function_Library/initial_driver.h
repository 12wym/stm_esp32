#ifndef __INITIAL_DRVIVER_H__
#define __INITIAL_DRVIVER_H__

#include "stm32f1xx.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_def.h"

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"

#include "kj_driver.h"
#include "adc_driver.h"
#include "key_driver.h"
#include "timer_driver.h"
#include "uart_driver.h"

#define ADC_CHANNEL_SIZE 6
#define ADC_CHANNEL_MAX 3000
#define ADC_CHANNEL_MIN 1000

#define ADC_INON				0x07		//0b00,0111 光耦对高低进行了翻转

extern volatile uint16_t timer_cnt;
extern volatile uint8_t generate_random_flag;


void Initial_prepheral(void);
int JUDGE_ADC_STATUS(void);
void task_control(void);
void case0_clear_flag(void);
void case0_run(void);
void case1_run(void);
void case2_run(void);
void case4_run(void);
void case20_clear_flag(void);
int case21_detectionADC(void);
void case22_non(void);
void case23_time(void);
void case24_all(void);

typedef enum 
{
	TASK0_STOP,
	TASK1_IDLE,
	TASK2_RUN,
	TASK3_TX,
	TASK4_FAULT,
}CONTROL_STATUS;

typedef enum 
{
	TASK20_IDLE,
	TASK21_DETECTION,
	TASK22_NON,
	TASK23_TIME,
	TASK24_ALL,
	TASK25_FINAL,
}CONTROL_SMALL_STATUS;

extern int time_start_flag;//计时开始标志位
extern int flip_start_flag;
extern int KJ_ret;//继电器返回值
extern int ADC_now_value,ADC_last_value;
extern int ADC_flip_ret;
extern CONTROL_STATUS TASK_now_status,TASK_next_status;//主任务状态
extern CONTROL_SMALL_STATUS TASK_SMALL_now_status,TASK_SMALL_next_stauts;//从任务状态
#endif
