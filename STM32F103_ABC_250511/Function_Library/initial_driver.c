#include "initial_driver.h"
#include "stdlib.h"
volatile uint8_t generate_random_flag = 0;
volatile uint16_t timer_cnt = 0;


int KJ_ret;//继电器状态返回值
int time_start_flag;//计数开始标志位
int exe = 0;
int flip_start_flag;
int ADC_now_value = 0,ADC_last_value = 1;
CONTROL_STATUS TASK_now_status,TASK_next_status;//主任务状态变量
CONTROL_SMALL_STATUS TASK_SMALL_now_status,TASK_SMALL_next_stauts = TASK20_IDLE;//从任务状态变量

int ADC_flip_ret = 0;

int check_adc_status() {
    ADC_now_value = JUDGE_ADC_STATUS();  // 读取当前ADC值

    if (ADC_last_value == 0 && ADC_now_value == 1) {
        // ADC 发生变化，执行相应的逻辑
			return 1;
		}
//		if(ADC_last_value == 0 && ADC_now_value == 0)
//			return 0;
    // 更新上一次的值
    ADC_last_value = ADC_now_value;
		return 0;
}

//对ADC采集数据与预设对比，返回当前状态值
int JUDGE_ADC_STATUS(void)
{
	if(status_value(ADC_INON,ADC_CHANNEL_SIZE) == 2)//0b00,0111
		return 1;
	else if(status_value(0,ADC_CHANNEL_SIZE) == 2)
		return 2;
	else
		return 0;
	//return -1;
}

void non_clear(void)
{
	time_start_flag = 0;
	flip_start_flag = 0;
	ADC_flip_ret = 0;
	ADC_now_value = 0;
	ADC_last_value = 1;
}

/*寄存器初始化 统一配置*/
void Initial_prepheral(void)
{
	KJ_Init();          //继电器初始化
	KEY_Init();         //按键初始化
	ADC_Init();       	//ADC采集初始化
	Tim3_Init(1);      //TIM定时器中断 1ms 一次
	ADC_TIM_VALUE[0] = 0;
	ADC_TIM_VALUE[1] = 0;
	ADC_TIM_VALUE[2] = 0;
	ADC_TIM_VALUE[3] = 0;
	ADC_TIM_VALUE[4] = 0;
	ADC_TIM_VALUE[5] = 0;
	
//	while(1)
//	{
//		ADC_average_Getvalue();
//		LED_ON;
//		if(JUDGE_ADC_STATUS() == 1)
//			break;
//	}
//	init_tx_send();
	LED_OFF;
	TASK_next_status = TASK1_IDLE;
}

/**
 * @description: 急停清理标志位，进入下一状态
 * @return {*}
 */
void case0_clear_flag(void)
{
	start_flag = 0;
	interrupt_flag = 0;
	time_total_cnt = 0;
	time_set_cnt = 0;
	all_cycle_cnt = 0;
	ADC_now_value = 0;
	ADC_last_value = 1;
	ADC_flip_ret = 0;
	all_row = 1;
	all_col = 1;
	ADC_TIM_VALUE[0] = 0;
	ADC_TIM_VALUE[1] = 0;
	ADC_TIM_VALUE[2] = 0;
	ADC_TIM_VALUE[3] = 0;
	ADC_TIM_VALUE[4] = 0;
	ADC_TIM_VALUE[5] = 0;
	TASK_next_status = TASK2_RUN;
}

/**
 * @description: 主状态case0运行
 * @return {*}
 */
void case0_run(void)
{
	KJ_next_status = STATUS_HEAD;//进入继电器dafault状态
	KJ_control();
}

/**
 * @description: 主状态case1运行
 * @return {*}
 */
void case1_run(void)
{
	//ADC_Getvalue();
	//if((JUDGE_ADC_STATUS() == 1) && KJ_control() == 0)//按键松开且ADC,继电器状态是初始状态
	if(KJ_control() == 0)//按键松开且ADC,继电器状态是初始状态
	{
	//if(KJ_control() == 0)//按键松开且ADC,继电器状态是初始状态      调试用
//		init_tx_send();
		TASK_next_status = TASK2_RUN;
	}
	else
	{
		TASK_next_status = TASK_next_status;
	}
}

/**
 * @description: 从状态case20清理标志位，进入下一状态
 * @return {*}
 */
void case20_clear_flag(void)
{
	if(g_usart_rx_sta == 1)
	{
		if(g_usart_rx_buf[2] == 0x91 && g_usart_rx_buf[3] == 0x01)
		{	
			TASK_SMALL_next_stauts = TASK24_ALL;
			//printf("all de\r\n");
		}
		else
		{
			//printf("rx stay\r\n");
			TASK_SMALL_next_stauts = TASK21_DETECTION;
		}
		g_usart_rx_sta = 0;
	}
	else
	{
		TASK_SMALL_next_stauts = TASK_SMALL_next_stauts;
	}
}
/**
 * @description: 从状态case21检测ADC是否正常
 * @return {返回ADC状态值}
 */
int case21_detectionADC(void)
{
	ADC_Getvalue();
	//return status_value(ADC_INON,ADC_CHANNEL_SIZE);
	return 1;// 调试用
}
/**
 * @description: 非全相检测
 * @return {*}
 */
void case22_non(void)
{
	if(KJ_ret && row >= 0 && row < 3 && col >= 0 && col < 7)//判断是否产生非全相信号且接收是否正确
	{
		//printf("KJ_ret\r\n");
		TASK_SMALL_next_stauts = TASK23_TIME;
		//printf("TASK23_TIME\r\n");
	}
	else
		TASK_SMALL_next_stauts = TASK_SMALL_next_stauts;
}

/**
 * @description: 计时非全相时间
 * @return {*}
 */
void case23_time(void)
{
	flip_start_flag = 1;
	if(interrupt_flag)//定时采集ADC值，判断是否恢复初始值
	{
		ADC_average_Getvalue();//调试注释掉使用要放出来
		interrupt_flag = 0;
		ADC_flip_ret = check_adc_status();
		if(JUDGE_ADC_STATUS() == 1 && ADC_flip_ret)//恢复初始值，计时结束
		{
			delay_ms(10);
//			//printf("JUDGE ok\r\n");
			if(JUDGE_ADC_STATUS() == 1)//恢复初始值，计时结束
			{
				non_clear();
				KJ_next_status = STATUS_HEAD;
				KJ_control();
				TASK_SMALL_next_stauts = TASK20_IDLE;
				TASK_next_status = TASK3_TX;
			}
		}
	}
	if(JUDGE_ADC_STATUS() != 1)//ADC状态不为111000
	{
		time_start_flag = 1;//开始计时
	}
	else
		time_start_flag = time_start_flag;
}
/**
 * @description: 全检测阻塞运行，向stm32发送数据
 * @return {*}
 */
void case24_all(void)
{
	while(!generate_random_flag);
	if (generate_random_flag)
	{
		srand(HAL_GetTick());  // 每次都重新设置种子，提高随机性（可选）
		time_set_cnt = 1700 + rand() % 101;
		all_tx_send();
		test_time_start = 0;
		generate_random_flag = 0;
	}
}
/**
 * @description: 主状态case2运行
 * @return {*}
 */
void case2_run(void)
{
	int ret;
	//printf("case2_run\r\n");
	TASK_SMALL_now_status = TASK_SMALL_next_stauts;
	switch(TASK_SMALL_now_status)
	{
		case TASK20_IDLE:{
			//printf("in idle\r\n");
			case20_clear_flag();
		}break;
		case TASK21_DETECTION:{
			//LED_OFF;
			ret = case21_detectionADC();//ADC初始状态正确
			if(ret == 1)
			{
				//printf("in DETECTION\r\n");
				TASK_SMALL_next_stauts = TASK22_NON;
			}
			else
				TASK_SMALL_next_stauts = TASK_SMALL_next_stauts;
		}break;
		case TASK22_NON:{
			//printf("in NON\r\n");
			KJ_feedback();
			KJ_ret = KJ_control();
			case22_non();
		}break;
		case TASK23_TIME:{
			//printf("in TIME\r\n");
			case23_time();
		}break;
		case TASK24_ALL:{
			//printf("in all\r\n");
			all_detection();
		}break;
		case TASK25_FINAL:
    	all_final_tx_send();
			KJ_next_status = STATUS_HEAD;
			KJ_control();
			TASK_SMALL_next_stauts = TASK20_IDLE;
			break;
		default:
			TASK_SMALL_next_stauts = TASK_SMALL_next_stauts;
		break;
	}
}
/**
 * @description: 主状态case4运行
 * @return {*}
 */
void case4_run(void)
{
	KJ_next_status = STATUS_HEAD;//继电器状态dafault
	KJ_feedback();
	KJ_ret = KJ_control();
	if(KJ_ret == 0)
	{
		TASK_next_status = TASK1_IDLE;
		TASK_SMALL_next_stauts = TASK20_IDLE;
	}
}
