#ifndef __SPI_MENU_H
#define __SPI_MENU_H

#include "Arduino.h"
#include <WiFi.h>
#include <WebServer.h>

//页码计数值，后续的串口发送数据之一
extern uint8_t page_num;
extern uint8_t page_dot;
extern uint32_t err_time;
//枚举类型声明
typedef enum TFT_PAGE_NUM//TFT页面
{
 PAGE_NUM0_HEAD,//默认界面
 PAGE_NUM1_ALLDET,//全检测
 PAGE_NUM2_CLOSE1,//第一组跳闸设定
 PAGE_NUM3_CLOSE2,//第二组跳闸跳闸设定
 PAGE_NUM_END,    //检测时间
 PAGE_NUM4_STOP,  //急停界面
};
extern TFT_PAGE_NUM Current_PAGE,Next_PAGE;

//枚举类型声明
typedef enum TFT_PAGE_DOT//TFT页面
{
 PAGE_DOT0_defaul,
 PAGE_DOT1_A,
 PAGE_DOT2_B,
 PAGE_DOT3_C,
 PAGE_DOT4_AB,
 PAGE_DOT5_AC,
 PAGE_DOT6_BC,
 PAGE_DOT7_TIM,
 PAGE_DOT8_end,
};
extern TFT_PAGE_DOT Current_DOT,Next_DOT;
/********************************
* 屏幕菜单划分【X均 0-240】
* Y:00-40   -> 设备状态
* Y:40-80   -> 回采计时
* Y:80-290  -> 测试方法
* Y:290-320 -> WIFI状态
********************************/
#define MODE_Zone_ALLWHITE  lcd_fill(0,  0,320, 29,WHITE)//工作模式区域全白
#define TIME_Zone_ALLWHITE  lcd_fill(0, 31,320, 59,WHITE)//回采计时区域全白
#define TEST_Zone_ALLWHITE  lcd_fill(0, 81,320,215,WHITE)//测试方法区域全白
#define WIFI_Zone_ALLWHITE  lcd_fill(0,211,320,240,WHITE)//WIFI状态区域全白

/* 函数声明 */
void TFT_WIFI_CONNECT();
void TFT_WIFI_DISCONNECT();
void tft_page_num_fsm();
void tft_page_dot_fsm();
void TFT_MODE(char* work_mode,uint16_t mode_color);
void TFT_PAGE_NAME_SET(char* page_name);
void tft_page_alldet();
void tft_page_close1();
void tft_page_close2();
void tft_page_time();
void tft_page_stop();
void tft_page_dot_A();
void tft_page_dot_B();
void tft_page_dot_C();
void tft_page_dot_AB();
void tft_page_dot_AC();
void tft_page_dot_BC();
void tft_page_dot_TIM();
void tft_page_dot_ALLWHITE();
void tft_page_num_ALLWHITE();
void tft_page_dot_err_time_page1(uint32_t ErrTime);
void tft_page_dot_err_time_page23(uint32_t ErrTime);

void tft_PAGE1_TIM01(uint32_t Det_Time);
void tft_PAGE1_TIM02(uint32_t Det_Time);
void tft_PAGE1_TIM03(uint32_t Det_Time);
void tft_PAGE1_TIM04(uint32_t Det_Time);
void tft_PAGE1_TIM05(uint32_t Det_Time);
void tft_PAGE1_TIM06(uint32_t Det_Time);
void tft_PAGE1_TIM07(uint32_t Det_Time);
void tft_PAGE1_TIM08(uint32_t Det_Time);
void tft_PAGE1_TIM09(uint32_t Det_Time);
void tft_PAGE1_TIM10(uint32_t Det_Time);
void tft_PAGE1_TIM11(uint32_t Det_Time);
void tft_PAGE1_TIM12(uint32_t Det_Time);
void tft_PAGE23_TIM(uint32_t Det_Time);
#endif
