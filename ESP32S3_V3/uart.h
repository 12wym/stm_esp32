#ifndef __UART_H
#define __UART_H

#include "Arduino.h"

/* 引脚定义 */
/* 串口0默认已经使用了固定IO(GPIO43为U0TXD,GPIO44为U0RXD)  
 * 
 */
#define TX1_PIN 17 //与串口打印机通讯
#define RX1_PIN 18
#define TX2_PIN 19 //与STM32通讯
#define RX2_PIN 20
#define Print_time 1200 //持续打印时间，单位毫秒

extern char PRINT_HEAD[11];
extern char PRINT_TAIL[2];
extern char PRINT_A1OFF_BCON[30];
extern char PRINT_B1OFF_ACON[30];
extern char PRINT_C1OFF_ABON[30];
extern char PRINT_A2OFF_BCON[30];
extern char PRINT_B2OFF_ACON[30];
extern char PRINT_C2OFF_ABON[30];
extern char PRINT_A1B1OFF_CON[31];
extern char PRINT_A1C1OFF_BON[31];
extern char PRINT_B1C1OFF_AON[31];
extern char PRINT_A2B2OFF_CON[31];
extern char PRINT_A2C2OFF_BON[31];
extern char PRINT_B2C2OFF_AON[31];
//枚举类型声明
typedef enum ESP_UART_STATE//TFT页面
{
 UART_TASK0_HEAD,//初始状态
 UART_TASK1_STM_TX,//ESP发送指令给STM
 UART_TASK2_STM_RX,//ESP接收STMS回传
 UART_TASK3_STM_ADRESS,//回传数据解析
 UART_TASK4_STM_DISPLAY,//小票打印机显示
 UART_TASK_END,
};
extern ESP_UART_STATE Current_ESP_STATE,Next_ESP_STATE;

//枚举类型声明_小票打印机输出状态
typedef enum PRINT_STATE//TFT页面
{
 PRINT_TASK_HEAD,//初始状态
 PRINT_TASK1_A1OFF_BCON,
 PRINT_TASK2_B1OFF_ACON,
 PRINT_TASK3_C1OFF_ABON,
 PRINT_TASK4_A1B1OFF_CON,
 PRINT_TASK5_B1C1OFF_AON,
 PRINT_TASK6_A1C1OFF_BON,
 PRINT_TASK7_A2OFF_BCON,
 PRINT_TASK8_B2OFF_ACON,
 PRINT_TASK9_C2OFF_ABON,
 PRINT_TASK10_A2B2OFF_CON,
 PRINT_TASK11_B2C2OFF_AON,
 PRINT_TASK12_A2C2OFF_BON,
 PRINT_TASK_END,
};
extern PRINT_STATE Current_PRINT_STATE,Next_PRINT_STATE;
/* 函数声明 */
void uart_init(uint8_t uartx, uint32_t baud);   /* uart初始化函数 */
bool uart_connect_stm32(void);
void UART_STM_PRINT_LOOP(void);
void UART_TASK_HEAD(void);
void UART_TASK_STM_TX(void);
void UART_TASK_STM_RX(void);
void UART_TASK_STM_ADRESS(void);
void UART_TASK_STM_DISPLAY(void);
void sendNumberAsGB2312(int number);

void Serial2CallBack_STOP(void);
#endif
