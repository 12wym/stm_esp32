#ifndef __FSM_H
#define __FSM_H

#include "key.h"
#include "timer.h"
#include "spilcd.h"
#include "Arduino.h"
/**
 * @brief    主函数状态机声明
 * @param    无
 * @retval   无
 */
typedef enum MAIN_Task
{
 Task_0_MAIN_HEAD,//默认状态 
 Task_1_MAIN_KEYREAD,//按键读取状态  
 Task_2_MAIN_ESPUART,//串口收发状态  
 Task_3_MAIN_StopDetect,//急停判断
 Task_MAIN_END,
};
extern MAIN_Task MAIN_State,MAIN_Next_State;

/* 函数声明 */
void ESP32_FSM(void);
#endif
