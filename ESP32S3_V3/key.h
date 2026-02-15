#ifndef __KEY_H
#define __KEY_H

#include "Arduino.h"
#include "spilcd.h"

/* 引脚定义 */
#define LED0  1
#define KEY1 38
#define KEY2 42
#define KEY3 41
#define KEY4 39
#define KEY5 40
#define STOP_KEY 8
#define LEDON  digitalWrite(LED0,HIGH)
#define LEDOFF digitalWrite(LED0, LOW)

/* 函数声明 */
void key_init();
void key_show_demo();
void LED_delay(uint8_t i);
void Key1_Interrupt_Handler();
void Key2_Interrupt_Handler();
void Key3_Interrupt_Handler();
void Key4_Interrupt_Handler();
void Key5_Interrupt_Handler();
void STOP_KEY_Interrupt_Handler();
bool KEY_Press(int KEY_NUM);
void KEY_ALL_READ_LOOP();

#endif
