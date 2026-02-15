#ifndef __STOP_H
#define __STOP_H

#include "Arduino.h"
#include "key.h"
#include "fsm.h"
#include "uart.h"
#include "timer.h"
#include "spilcd.h"
#include "spi_menu.h"

extern bool STOP_PRESS_FLAG;
extern MAIN_Task MAIN_Next_State;
extern uint8_t  page_num;//页码
extern uint8_t  page_dot;//光标
extern uint32_t err_time;//精度时间 单位ms
extern int KEY_Press_Val;//记录按键是否被按下
void STOP_DETECT(void);
void TFT_MAIN_StopDetect(void);
void DATA_Clear(void);
void Print_Stop(void);
#endif
