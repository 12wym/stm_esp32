#include "timer.h"
#include "esp_timer.h"

//定时器标志位
#define  Time_Flag_Num 10 //标志位数量
uint16_t Time_Flag_Val[Time_Flag_Num] = {0}; //标志位数值
uint16_t Time_Flag_Max[Time_Flag_Num] = {0}; //标志位最大数值
//计时器句柄变量
esp_timer_handle_t Timer;  
/*********************
*名称  定时器中断初始化
*********************/
void timer_init() 
{
  esp_timer_init();
  //配置定时器结构体
  esp_timer_create_args_t args = {
        .callback = TIM1Iesp_timer_Init,   //回调函数
        .arg = (void*)1,                   //传递给回调的参数
        .dispatch_method = ESP_TIMER_TASK, //ESP32定时器任务类型
        .name = "TIM1",                    //定时器名称 esp_timer_dump()函数会用
        .skip_unhandled_events = false,};
  //定时器创建
  esp_timer_create(&args, &Timer);
  //开启定时器循环,执行时间（10ms一次）
  esp_timer_start_periodic(Timer, 10e3); 
}

/*********************
*名称 定时器服务中断函数
*功能 定时器标志位每10ms递加一次 
*********************/
void TIM1Iesp_timer_Init(void *args)
{
 for(uint8_t i=0; i<(uint8_t)Time_Flag_Num; i++)
  {
    if(Time_Flag_Val[i] <= Time_Flag_Max[i]){Time_Flag_Val[i]++;}
  }
}

/*********************
*名称 定时器超时函数
*功能 实现非阻塞任务
*参数 Flag_Num选用定时器标志位，范围 0 - Time_Flag_Num
*参数 Flag_Val定时时间，单位S
*使用说明
*Flag_Num =0 已使用
*********************/
bool Timeout_setting(uint8_t Flag_Num, float Flag_Val){
 Time_Flag_Max[Flag_Num] = (uint16_t)100*Flag_Val;
 //超时 返回false
 if(Time_Flag_Val[Flag_Num] >= Time_Flag_Max[Flag_Num]){
    Time_Flag_Val[Flag_Num]  = 0;
    Time_Flag_Max[Flag_Num]  = 0;
    return false;
   }
 //未超时 返回true
  else{
    return true;
   }
}
