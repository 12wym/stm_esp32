#include <SPI.h>
#include "font.h"
#include "spilcd.h"
#include "spi_menu.h"

enum TFT_PAGE_NUM Current_PAGE,Next_PAGE=PAGE_NUM1_ALLDET;
enum TFT_PAGE_DOT Current_DOT,Next_DOT;
uint8_t  page_num = 1;//页码
uint8_t  page_dot = 1;//光标
uint32_t err_time = 1;//精度时间 单位ms
/******************************************************************************************
* 
* 简介 屏幕菜单切换状态机程序
*
******************************************************************************************/
void tft_page_num_fsm(){
  Current_PAGE = Next_PAGE;
  switch(Current_PAGE)
  {
    case PAGE_NUM0_HEAD:  {;}break;
    case PAGE_NUM1_ALLDET:{tft_page_alldet();}break;
    case PAGE_NUM2_CLOSE1:{tft_page_close1();}break;
    case PAGE_NUM3_CLOSE2:{tft_page_close2();}break;
    case PAGE_NUM_END:    {;}break;
    case PAGE_NUM4_STOP:  {tft_page_stop();  }break;         
    default: break;            
  }  
}

//简介 屏幕菜单-全检测页面
void tft_page_alldet(){
    //显示工作模式
    TFT_MODE("SETTING",GREEN);
    //显示工作状态
    TFT_PAGE_NAME_SET("NO.1 ALL DET");
    //背景色
    lcd_fill(0, 61,320,209,WHITE);
    //精度时间设置
    lcd_show_string(0,62, 320, 16, LCD_FONT_16,"ABC_State_Detect",BLACK);
    //显示初始采样精度
    //tft_page_dot_err_time_page1(1);
    //光标显示
    lcd_fill(140,68,145,73,GREEN);
    //ABC线圈校验时间
    lcd_show_string(0,85 , 240, 16, LCD_FONT_16,"TIM_A1:",BLACK);lcd_show_string(110,85 , 240, 16, LCD_FONT_16,"TIM_A1B1:",BLACK);
    lcd_show_string(0,105, 240, 16, LCD_FONT_16,"TIM_B1:",BLACK);lcd_show_string(110,105, 240, 16, LCD_FONT_16,"TIM_B1C1:",BLACK);
    lcd_show_string(0,125, 240, 16, LCD_FONT_16,"TIM_C1:",BLACK);lcd_show_string(110,125, 240, 16, LCD_FONT_16,"TIM_A1C1:",BLACK);
    lcd_show_string(0,145, 240, 16, LCD_FONT_16,"TIM_A2:",BLACK);lcd_show_string(110,145, 200, 16, LCD_FONT_16,"TIM_A2B2:",BLACK);
    lcd_show_string(0,165, 240, 16, LCD_FONT_16,"TIM_B2:",BLACK);lcd_show_string(110,165, 240, 16, LCD_FONT_16,"TIM_B2C2:",BLACK);
    lcd_show_string(0,185, 240, 16, LCD_FONT_16,"TIM_C2:",BLACK);lcd_show_string(110,185, 240, 16, LCD_FONT_16,"TIM_A2C2:",BLACK);
}
//简介 屏幕菜单-第1组跳闸线圈页面
void tft_page_close1(){
    //显示工作模式
    TFT_MODE("SETTING",GREEN);
    //显示工作状态
    TFT_PAGE_NAME_SET("NO.2 Coil-1");
    //背景色
    lcd_fill(0, 61,320,209,WHITE);
    //ABC线圈状态
    lcd_show_string(0,85 , 240, 16, LCD_FONT_16,"Tiao_Coil_A1",BLACK);
    lcd_show_string(0,105, 240, 16, LCD_FONT_16,"Tiao_Coil_B1",BLACK);
    lcd_show_string(0,125, 240, 16, LCD_FONT_16,"Tiao_Coil_C1",BLACK);
    lcd_show_string(0,145, 240, 16, LCD_FONT_16,"Tiao_Coil_A1B1",BLACK);
    lcd_show_string(0,165, 240, 16, LCD_FONT_16,"Tiao_Coil_B1C1",BLACK);
    lcd_show_string(0,185, 240, 16, LCD_FONT_16,"Tiao_Coil_A1C1",BLACK);
    lcd_show_string(140,125, 240, 16, LCD_FONT_16,"ERR_TIME(mS):",BLACK);
    lcd_show_string(140,145, 240, 16, LCD_FONT_16,"DET_TIME(mS):",BLACK);
    //显示初始采样精度
    tft_page_dot_err_time_page23(1);
    //显示光标
    page_dot = 1;
    Next_DOT = PAGE_DOT1_A;
    tft_page_dot_A();
}
//简介 屏幕菜单-第2组跳闸线圈页面
void tft_page_close2(){
    //显示工作状态
    TFT_MODE("SETTING",GREEN);
    //显示工作状态
    TFT_PAGE_NAME_SET("NO.3 Coil-2");
    //背景色
    lcd_fill(0, 61,320,209,WHITE);
    //ABC线圈状态
    lcd_show_string(0,85 , 240, 16, LCD_FONT_16,"Tiao_Coil_A2",BLACK);
    lcd_show_string(0,105, 240, 16, LCD_FONT_16,"Tiao_Coil_B2",BLACK);
    lcd_show_string(0,125, 240, 16, LCD_FONT_16,"Tiao_Coil_C2",BLACK);
    lcd_show_string(0,145, 240, 16, LCD_FONT_16,"Tiao_Coil_A2B2",BLACK);
    lcd_show_string(0,165, 240, 16, LCD_FONT_16,"Tiao_Coil_B2C2",BLACK);
    lcd_show_string(0,185, 240, 16, LCD_FONT_16,"Tiao_Coil_A2C2",BLACK);
    lcd_show_string(140,125, 240, 16, LCD_FONT_16,"ERR_TIME(mS):",BLACK);
    lcd_show_string(140,145, 240, 16, LCD_FONT_16,"DET_TIME(mS):",BLACK);
    //显示初始采样精度
    tft_page_dot_err_time_page23(1);
    //显示光标
    page_dot = 1;
    Next_DOT = PAGE_DOT1_A;
    tft_page_dot_A();
}
//简介 屏幕菜单-急停
void tft_page_stop(){
    //显示工作状态
    TFT_MODE("ERR",RED);
    //显示工作状态
    TFT_PAGE_NAME_SET("STOP");
    lcd_fill(0, 61,320,209,RED);
}
//简介 屏幕显示设备工作模式
void TFT_MODE(char* work_mode,uint16_t mode_color){
  MODE_Zone_ALLWHITE;
  lcd_show_string(0,  5, 240, 24, LCD_FONT_24,"MODE:",BLACK);
  lcd_show_string(70, 5, 240, 24, LCD_FONT_24, work_mode ,mode_color);    
}
//简介 屏幕显示页数
void TFT_PAGE_NAME_SET(char* page_name){
  TIME_Zone_ALLWHITE;
  lcd_show_string(0,  32, 240, 24, LCD_FONT_24, "PAGE:",BLACK);
  lcd_show_string(70, 32, 240, 24, LCD_FONT_24, page_name ,BLACK);
  //lcd_show_xnum(135,   45, sampling_time  ,5, LCD_FONT_24,NUM_SHOW_ZERO,GRAYBLUE);  
}
/******************************************************************************************
* 
* 简介 屏幕菜单光标状态机程序
*
******************************************************************************************/
void tft_page_dot_fsm(){
  Current_DOT = Next_DOT;
  switch(Current_DOT)
  {
    case PAGE_DOT1_A:  {tft_page_dot_A();}break;
    case PAGE_DOT2_B:  {tft_page_dot_B();}break;
    case PAGE_DOT3_C:  {tft_page_dot_C();}break;
    case PAGE_DOT4_AB: {tft_page_dot_AB();}break;
    case PAGE_DOT5_AC: {tft_page_dot_AC();}break;    
    case PAGE_DOT6_BC: {tft_page_dot_BC();}break;   
    case PAGE_DOT7_TIM:{tft_page_dot_TIM();}break;        
    default: break;          
  }}

//光标0
void tft_page_dot_A(){tft_page_dot_ALLWHITE()  ;lcd_fill(100,90,105,95,GREEN);}
//光标1
void tft_page_dot_B(){tft_page_dot_ALLWHITE()  ;lcd_fill(100,110,105,115,GREEN);}
//光标2
void tft_page_dot_C(){tft_page_dot_ALLWHITE()  ;lcd_fill(100,130,105,135,GREEN);}
//光标3
void tft_page_dot_AB(){tft_page_dot_ALLWHITE() ;lcd_fill(115,150,120,155,GREEN);}
//光标4
void tft_page_dot_AC(){tft_page_dot_ALLWHITE() ;lcd_fill(115,170,120,175,GREEN);}
//光标5
void tft_page_dot_BC(){tft_page_dot_ALLWHITE() ;lcd_fill(115,190,120,195,GREEN);}
//光标6
void tft_page_dot_TIM(){tft_page_dot_ALLWHITE();lcd_fill(265,130,270,135,GREEN);}
//光标点全清空
void tft_page_dot_ALLWHITE(){
lcd_fill(100,90,105,95,WHITE);  
lcd_fill(100,110,105,115,WHITE); 
lcd_fill(100,130,105,135,WHITE); 
lcd_fill(115,150,120,155,WHITE); 
lcd_fill(115,170,120,175,WHITE); 
lcd_fill(115,190,120,195,WHITE);
lcd_fill(265,130,270,135,WHITE); 
}
//ADC采集误差时间设定ERR_TIME,初始值为50ms，50-40-30-20-10ms之间波动
void tft_page_dot_err_time_page1(uint32_t ErrTime) {lcd_show_xnum(110,100,ErrTime,2,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_page_dot_err_time_page23(uint32_t ErrTime){lcd_show_xnum(245,125,ErrTime,2,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
//数字全清空
void tft_page_num_ALLWHITE(){
lcd_fill(60,85,100,105,WHITE);  
lcd_fill(60,105,100,145,WHITE); 
lcd_fill(60,125,100,145,WHITE); 
lcd_fill(185,85,225,105,WHITE);  
lcd_fill(185,105,225,125,WHITE); 
lcd_fill(185,125,225,145,WHITE); 
lcd_fill(60,145,100,165,WHITE);  
lcd_fill(60,165,100,185,WHITE); 
lcd_fill(60,185,100,205,WHITE); 
lcd_fill(185,145,225,165,WHITE); 
lcd_fill(185,165,225,185,WHITE); 
lcd_fill(185,185,225,205,WHITE);
}
//ADC采集时间接收显示
void tft_PAGE1_TIM01(uint32_t Det_Time){lcd_show_xnum(60,85 ,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM02(uint32_t Det_Time){lcd_show_xnum(60,105,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM03(uint32_t Det_Time){lcd_show_xnum(60,125,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM04(uint32_t Det_Time){lcd_show_xnum(185,85 ,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM05(uint32_t Det_Time){lcd_show_xnum(185,105,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM06(uint32_t Det_Time){lcd_show_xnum(185,125,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM07(uint32_t Det_Time){lcd_show_xnum(60,145,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM08(uint32_t Det_Time){lcd_show_xnum(60,165,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM09(uint32_t Det_Time){lcd_show_xnum(60,185,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM10(uint32_t Det_Time){lcd_show_xnum(185,145,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM11(uint32_t Det_Time){lcd_show_xnum(185,165,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE1_TIM12(uint32_t Det_Time){lcd_show_xnum(185,185,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
void tft_PAGE23_TIM(uint32_t Det_Time) {lcd_show_xnum(245,145,Det_Time,5,LCD_FONT_16,NUM_SHOW_NOZERO,BLACK);}
/********************************
* 简介 屏幕显示WIFI未连接状态
********************************/
void TFT_WIFI_DISCONNECT(){
  WIFI_Zone_ALLWHITE;
  //显示WIFI未连接信息
  lcd_show_string(0, 215, 240,24,LCD_FONT_24,"WIFI Disconnection",RED);   
}
/********************************
* 简介 屏幕显示WIFI已连接状态与IP地址
********************************/
void TFT_WIFI_CONNECT(){
  WIFI_Zone_ALLWHITE;
  //显示WIFI已连接提示
  lcd_show_string(0, 290, 240,24,LCD_FONT_24,"IP:",BLACK);   
  /*显示WIFI的IP地址*/
  char WIFI_IP[4];
  //获取本地IP地址
  IPAddress ip = WiFi.localIP();
  for(uint8_t i = 0; i < 4; i++)
  {
    WIFI_IP[i] = ip[i];
    lcd_show_num(i*50+45, 290, WIFI_IP[i],3,LCD_FONT_24,BLACK);
    if(i<3){
    lcd_show_string(i*50+85, 290, 10,24,LCD_FONT_24,".",BLACK); }
  }
}
