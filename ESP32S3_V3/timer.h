#ifndef __TIMER_H
#define __TIMER_H

#include "Arduino.h"

//计时器句柄变量
extern esp_timer_handle_t Timer; 
/* 函数声明 */
void timer_init();
void TIM1Iesp_timer_Init(void *args);
bool Timeout_setting(uint8_t Flag_Num,float Flag_Val);
#endif
