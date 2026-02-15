
#include "key.h"
#include "fsm.h"
#include "timer.h"
#include "spi_menu.h"
/****************************
* 名称 初始化按键【中断】
****************************/
void key_init() 
{
 pinMode(KEY1, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(KEY1), Key1_Interrupt_Handler, RISING);
 pinMode(KEY2, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(KEY2), Key2_Interrupt_Handler, RISING);
 pinMode(KEY3, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(KEY3), Key3_Interrupt_Handler, RISING);
 pinMode(KEY4, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(KEY4), Key4_Interrupt_Handler, RISING);
 pinMode(KEY5, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(KEY5), Key5_Interrupt_Handler, RISING); 
 pinMode(STOP_KEY,INPUT_PULLUP);attachInterrupt(digitalPinToInterrupt(STOP_KEY), STOP_KEY_Interrupt_Handler, FALLING); 
}

/****************************
* 名称 按键枚举变量
****************************/
typedef enum//KEY按键当前状态
{
 Task_0_KEY0,//初始化状态 不存在这个按键 
 Task_1_KEY1,  
 Task_2_KEY2,  
 Task_3_KEY3,  
 Task_4_KEY4,
 Task_5_KEY5,
}KEY_Task;
 KEY_Task KEY_State;
 KEY_Task KEY_Next_State;


/****************************
* 名称 急停按键中断函数中断函数
****************************/
bool STOP_PRESS_FLAG = false;
void STOP_KEY_Interrupt_Handler(){
     
     if(!digitalRead(STOP_KEY)){
        STOP_PRESS_FLAG = true;
      }
} 
/****************************
* 名称 按键1中断函数
****************************/
//记录按键是否被按下
int KEY_Press_Val = 0;
void Key1_Interrupt_Handler()
{
  //Serial.println("按键中断1");
  KEY_Press_Val  = KEY1;
  if(MAIN_Next_State == Task_1_MAIN_KEYREAD) 
     KEY_Next_State = Task_1_KEY1;
}
/****************************
* 名称 按键2中断函数
****************************/
void Key2_Interrupt_Handler()
{
  //Serial.println("按键中断2");
  KEY_Press_Val  = KEY2;
  if(MAIN_Next_State == Task_1_MAIN_KEYREAD)
     KEY_Next_State = Task_2_KEY2;  
}
/****************************
* 名称 按键3中断函数
****************************/
void Key3_Interrupt_Handler()
{
  //Serial.println("按键中断3");
  KEY_Press_Val  = KEY3;
  if(MAIN_Next_State == Task_1_MAIN_KEYREAD)
     KEY_Next_State = Task_3_KEY3; 
}
/****************************
* 名称 按键4中断函数
****************************/
void Key4_Interrupt_Handler()
{
  //Serial.println("按键中断4");
  KEY_Press_Val  = KEY4;
  if(MAIN_Next_State == Task_1_MAIN_KEYREAD)
     KEY_Next_State = Task_4_KEY4;
}
/****************************
* 名称 按键5中断函数
****************************/
void Key5_Interrupt_Handler()
{
  //Serial.println("按键中断5");
  KEY_Press_Val  = KEY5;
  if(MAIN_Next_State == Task_1_MAIN_KEYREAD)
     KEY_Next_State = Task_5_KEY5; 
}

/****************************
* 名称 按键读取函数
****************************/
bool KEY_Press(int KEY_NUM)
{ 
  KEY_State = KEY_Next_State;
  //Serial.println(KEY_State);
  switch(KEY_State)
  {
    case Task_0_KEY0:{
          KEY_Press_Val =0;
          return false;
         }break;
    //显示屏页面光标切换向上
    case Task_1_KEY1:{
         if(KEY_Press_Val == KEY_NUM)
         {
           LED_delay(10);
           if(digitalRead(KEY_NUM) == HIGH)
             {
              //页面模板循环遍历
              page_dot  = static_cast<uint8_t>(Next_DOT);
              Next_DOT = static_cast<TFT_PAGE_DOT>(--page_dot);
              if(Next_DOT < PAGE_DOT1_A){Next_DOT = PAGE_DOT7_TIM;page_dot=7;}
              //按键的状态机
              KEY_Next_State = Task_0_KEY0; 
              return true;
             }
           else {return false;}
          }
          return false;
         }break;
    //未使用
    case Task_2_KEY2:{
          if(KEY_Press_Val == KEY_NUM)
          {
           LED_delay(10);
           if(digitalRead(KEY_NUM) == HIGH) {KEY_Next_State = Task_0_KEY0; return true;}
           else {return false;}
          }
          return false;
         }break;
         
    case Task_3_KEY3:{
          if(KEY_Press_Val == KEY_NUM)
          {
           LED_delay(10);
           if(digitalRead(KEY_NUM) == HIGH) 
            {
              //页面模板循环遍历
              page_num  = static_cast<uint8_t>(Next_PAGE);
              Next_PAGE = static_cast<TFT_PAGE_NUM>(++page_num);
              if(Next_PAGE >= PAGE_NUM_END) {Next_PAGE = PAGE_NUM1_ALLDET; page_num=1;}
              //按键的状态机
              KEY_Next_State = Task_0_KEY0; 
              return true;
            }
           else 
            {return false;}
          }
          return false;
         }break;
    //显示屏页面光标切换向下      
    case Task_4_KEY4:{
          if(KEY_Press_Val == KEY_NUM)
          {
           LED_delay(10);
           if(digitalRead(KEY_NUM) == HIGH)
           {
              //页面模板循环遍历
              page_dot  = static_cast<uint8_t>(Next_DOT);
              Next_DOT = static_cast<TFT_PAGE_DOT>(++page_dot);
              if(Next_DOT > PAGE_DOT7_TIM) {Next_DOT = PAGE_DOT1_A;page_dot=1;}
              //按键的状态机
              KEY_Next_State = Task_0_KEY0; 
              return true;
            }
           else {return false;}
          }
          return false;
         }break;
         
    case Task_5_KEY5:{
          if(KEY_Press_Val == KEY_NUM)
          {
           LED_delay(10);
           if(digitalRead(KEY_NUM) == HIGH) 
            {
              KEY_Next_State = Task_0_KEY0;
              return true;
            }
           else {return false;}
          }
          return false;
         }break; 
          
    default:{
          return false;
         }break;               
  }
}

/****************************
* 名称 亮灯延时-消抖-同时switch开关复位
****************************/
void LED_delay(uint8_t i){
     LEDON;     //灯亮
     delay(i); //消抖20ms
     LEDOFF;    //灯灭
     KEY_Press_Val =0;
     KEY_Next_State = Task_0_KEY0; 
}

/****************************
* 名称 按键循环遍历函数
****************************/
void KEY_ALL_READ_LOOP(){
  //翻页：页面刷新
  if(KEY_Press(KEY3)) {tft_page_num_fsm();}
  //全检测页面
  if(page_num==1){
     //光标串口数据发送
     if(KEY_Press(KEY5)){
        //进入主函数串口收发状态
        MAIN_Next_State = Task_2_MAIN_ESPUART;
        //显示屏模式切换
        TFT_MODE("WORKING",RED);
       }
     /*
     if(KEY_Press(KEY2)){
        err_time = err_time + 1;
        if(err_time>5) err_time=1;
        tft_page_dot_err_time_page1(err_time);
       }
       */
     }
  //用户自选检测页面
  else if(page_num==2||page_num==3){
     //光标向上
     if(KEY_Press(KEY1)){tft_page_dot_fsm();}
     //光标向下
     if(KEY_Press(KEY4)){tft_page_dot_fsm();}
     //光标串口数据发送
     if(KEY_Press(KEY5)){
        if(page_dot>=1 && page_dot<=6){
           //进入串口模式
           MAIN_Next_State = Task_2_MAIN_ESPUART;
           //显示屏模式切换
           TFT_MODE("WORKING",RED);
           }
        else{
           err_time = err_time + 1;
           if(err_time>5) err_time=1;
           tft_page_dot_err_time_page23(err_time);}  
     }
  }
}
