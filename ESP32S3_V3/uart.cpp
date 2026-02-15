#include "key.h"
#include "fsm.h"
#include "uart.h"
#include "timer.h"
#include "spilcd.h"
#include "spi_menu.h"
/**
* @brief       初始化UART
* @param       uartx：串口x
* @param       baud：波特率
* @retval      无
*/

enum ESP_UART_STATE Current_ESP_STATE,Next_ESP_STATE=UART_TASK0_HEAD;
enum PRINT_STATE Current_PRINT_STATE,Next_PRINT_STATE=PRINT_TASK_HEAD;
void uart_init(uint8_t uartx, uint32_t baud) 
{
    if (uartx == 0)
    {
        Serial.begin(baud);                                   /* 串口0初始化 */
    }
    else if (uartx == 1)
    {
        Serial1.begin(baud, SERIAL_8N1, RX1_PIN, TX1_PIN);    /* 串口1初始化 */
    }
    else if (uartx == 2)
    {
        Serial2.begin(baud, SERIAL_8N1, RX2_PIN, TX2_PIN);    /* 串口2初始化 */
        // 注册回调函数【急停控制】
        Serial2.onReceive(Serial2CallBack_STOP);
    }
}
/**
* @brief       串口2通讯的回调函数   
*/
void Serial2CallBack_STOP(void){

}

/**
* @brief       ESP32发送给STM32数据指令集
* @param       
* @param       
* @retval      
*/
char ESP2STM_ABC_ALL[4] = {0xAA,0xAB,0x91,0x01}; //功能码、数据

//帧头、功能码、数据
char ESP2STM_A1OFF_BCON[4]  = {0xAA,0xAB,0x92,0x01};
char ESP2STM_B1OFF_ACON[4]  = {0xAA,0xAB,0x92,0x02};
char ESP2STM_C1OFF_ABON[4]  = {0xAA,0xAB,0x92,0x03};
char ESP2STM_CON_A1B1OFF[4] = {0xAA,0xAB,0x92,0x04}; 
char ESP2STM_AON_B1C1OFF[4] = {0xAA,0xAB,0x92,0x05};
char ESP2STM_BON_A1C1OFF[4] = {0xAA,0xAB,0x92,0x06}; 

char ESP2STM_A2OFF_BCON[4]  = {0xAA,0xAB,0x93,0x01};
char ESP2STM_B2OFF_ACON[4]  = {0xAA,0xAB,0x93,0x02};
char ESP2STM_C2OFF_ABON[4]  = {0xAA,0xAB,0x93,0x03};
char ESP2STM_CON_A2B2OFF[4] = {0xAA,0xAB,0x93,0x04};
char ESP2STM_AON_B2C2OFF[4] = {0xAA,0xAB,0x93,0x05};
char ESP2STM_BON_A2C2OFF[4] = {0xAA,0xAB,0x93,0x06};


//小票打印机输出内容
char PRINT_HEAD[11] = {0x1B,0x40,0x1B,0x33,0x10,0x1D,0x21,0x00,0x1B,0x61,0x00};//打印机所需数据帧头
char PRINT_TAIL[2] = {0x0D,0x0A};//打印机所需数据帧尾

char PRINT_DETECT_TIME[9] = {0xBC,0xEC,0xB2,0xE2,0xCA,0xB1,0xBC,0xE4,0x3A};//检测时间：
char PRINT_MS[4] = {0xBA,0xC1,0xC3,0xEB};//毫秒

char PRINT_A1OFF_BCON[30] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x41,0x31,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x42,0x43,0xB1,0xD5,0xBA,0xCF};
char PRINT_B1OFF_ACON[30] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x42,0x31,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x41,0x43,0xB1,0xD5,0xBA,0xCF};
char PRINT_C1OFF_ABON[30] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x43,0x31,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x41,0x42,0xB1,0xD5,0xBA,0xCF};
char PRINT_A2OFF_BCON[30] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x41,0x32,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x42,0x43,0xB1,0xD5,0xBA,0xCF};
char PRINT_B2OFF_ACON[30] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x42,0x32,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x41,0x43,0xB1,0xD5,0xBA,0xCF};
char PRINT_C2OFF_ABON[30] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x43,0x32,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x41,0x42,0xB1,0xD5,0xBA,0xCF};
char PRINT_A1B1OFF_CON[31] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x41,0x31,0x42,0x31,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x43,0xB1,0xD5,0xBA,0xCF};
char PRINT_A1C1OFF_BON[31] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x41,0x31,0x43,0x31,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x42,0xB1,0xD5,0xBA,0xCF};
char PRINT_B1C1OFF_AON[31] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x42,0x31,0x43,0x31,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x41,0xB1,0xD5,0xBA,0xCF};
char PRINT_A2B2OFF_CON[31] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x41,0x32,0x42,0x32,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x43,0xB1,0xD5,0xBA,0xCF};
char PRINT_A2C2OFF_BON[31] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x41,0x32,0x43,0x32,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x42,0xB1,0xD5,0xBA,0xCF};
char PRINT_B2C2OFF_AON[31] = {0xD0,0xA3,0xD1,0xE9,0xD7,0xB4,0xCC,0xAC,0x3A,0xB7,0xD6,0xCE,0xBB,0x42,0x32,0x43,0x32,0xBF,0xAA,0xC2,0xB7,0x20,0xBA,0xCF,0xCE,0xBB,0x41,0xB1,0xD5,0xBA,0xCF};

// char* PRINT_A1OFF_BCON = "校验状态:分位A1开路 合位BC闭合\n";
// char* PRINT_B1OFF_ACON = "校验状态:分位B1开路 合位AC闭合\n";
// char* PRINT_C1OFF_ABON = "校验状态:分位C1开路 合位AB闭合\n";
// char* PRINT_A2OFF_BCON = "校验状态:分位A2开路 合位BC闭合\n";
// char* PRINT_B2OFF_ACON = "校验状态:分位B2开路 合位AC闭合\n";
// char* PRINT_C2OFF_ABON = "校验状态:分位C2开路 合位AB闭合\n";

// char* PRINT_A1B1OFF_CON = "校验状态:分位A1B1开路 合位C闭合\n";
// char* PRINT_A1C1OFF_BON = "校验状态:分位A1C1开路 合位B闭合\n";
// char* PRINT_B1C1OFF_AON = "校验状态:分位B1C1开路 合位A闭合\n";
// char* PRINT_A2B2OFF_CON = "校验状态:分位A2B2开路 合位C闭合\n";
// char* PRINT_A2C2OFF_BON = "校验状态:分位A2C2开路 合位B闭合\n";
// char* PRINT_B2C2OFF_AON = "校验状态:分位B2C2开路 合位A闭合\n";
/**
* @brief       ESP32串口发送函数
* @param       uartx：串口1 2
* @param       baud：115200波特率
* @retval      发送数据给STM32—>接收STM32数据—>显示时间、打印机打印
*/
void UART_STM_PRINT_LOOP(void){
  Current_ESP_STATE = Next_ESP_STATE;
  switch(Current_ESP_STATE)
  {
    case UART_TASK0_HEAD:       {UART_TASK_HEAD();}break;
    case UART_TASK1_STM_TX:     {UART_TASK_STM_TX();}break;//发送数据给STM32
    case UART_TASK2_STM_RX:     {UART_TASK_STM_RX();}break;//接收STM32发来的数据
    case UART_TASK3_STM_ADRESS: {UART_TASK_STM_ADRESS();}break;//解析STM32发来的数据
    case UART_TASK4_STM_DISPLAY:{UART_TASK_STM_DISPLAY();}break;//显示STM32发来的数据
    case UART_TASK_END:         {;}break;      
    default: break;            
  }   
}

/**
* @brief       默认状态
* @param       
* @param       
* @retval      
*/
void UART_TASK_HEAD(void){
  Next_PRINT_STATE = PRINT_TASK_HEAD;
  Next_ESP_STATE = UART_TASK0_HEAD;
  if(MAIN_Next_State == Task_2_MAIN_ESPUART){
     Next_ESP_STATE = UART_TASK1_STM_TX;
    }
}
/**
* @brief       ESP32发送数据给STM32
* @param       
* @param       
* @retval      帧头【0xAA】+帧头【0xAB】+功能码+数据+采样精度+帧尾【0xBB】
*/
void UART_TASK_STM_TX(void){
  if(page_num ==1){
     Serial2.write(ESP2STM_ABC_ALL,4);
     Serial2.write(err_time);
     Serial2.write(0xBB);
     Next_ESP_STATE = UART_TASK2_STM_RX;
  }
  else if(page_num ==2){
     Next_ESP_STATE = UART_TASK2_STM_RX;
     if(page_dot == 1){Serial2.write(ESP2STM_A1OFF_BCON,4);  Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 2){Serial2.write(ESP2STM_B1OFF_ACON,4);  Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 3){Serial2.write(ESP2STM_C1OFF_ABON,4);  Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 4){Serial2.write(ESP2STM_CON_A1B1OFF,4); Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 5){Serial2.write(ESP2STM_AON_B1C1OFF,4); Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 6){Serial2.write(ESP2STM_BON_A1C1OFF,4); Serial2.write(err_time); Serial2.write(0xBB);}
     else {Next_ESP_STATE = UART_TASK0_HEAD;}
  }
  else if(page_num ==3){
     Next_ESP_STATE = UART_TASK2_STM_RX;
     if(page_dot == 1){Serial2.write(ESP2STM_A2OFF_BCON,4);  Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 2){Serial2.write(ESP2STM_B2OFF_ACON,4);  Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 3){Serial2.write(ESP2STM_C2OFF_ABON,4);  Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 4){Serial2.write(ESP2STM_CON_A2B2OFF,4); Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 5){Serial2.write(ESP2STM_AON_B2C2OFF,4); Serial2.write(err_time); Serial2.write(0xBB);}
     else if(page_dot == 6){Serial2.write(ESP2STM_BON_A2C2OFF,4); Serial2.write(err_time); Serial2.write(0xBB);}
     else {Next_ESP_STATE = UART_TASK0_HEAD;}
  }
  else {Next_ESP_STATE = UART_TASK0_HEAD;}
}
/**
* @brief       ESP32等待接收STM32回传
* @param       
* @param       
* @retval      
*/
bool UART_TASK_STM_RX_Flag = false;
char UART_TASK_STM_RX_Singal_Data;
char UART_TASK_STM_RX_Data[6]; //存储STM32回传数据
uint8_t UART_TASK_STM_RX_Data_NUM = 0;
void UART_TASK_STM_RX(void){
     if(Serial2.available()){
        UART_TASK_STM_RX_Singal_Data = Serial2.read();
        //帧头判断：开始接收数据
        if(UART_TASK_STM_RX_Singal_Data == 0xAA){UART_TASK_STM_RX_Flag =true;}
        if(UART_TASK_STM_RX_Flag){
           UART_TASK_STM_RX_Data[UART_TASK_STM_RX_Data_NUM] = UART_TASK_STM_RX_Singal_Data;
           UART_TASK_STM_RX_Data_NUM++;}
        //帧尾判断：停止接收数据
        if(UART_TASK_STM_RX_Data_NUM==6 && UART_TASK_STM_RX_Singal_Data == 0xBB && UART_TASK_STM_RX_Flag==true){
           //Serial.print(UART_TASK_STM_RX_Data_NUM);
           UART_TASK_STM_RX_Data_NUM=0;
           UART_TASK_STM_RX_Flag=false;
           //进入数据解析状态
           Next_ESP_STATE = UART_TASK3_STM_ADRESS;}
        //数据过长：清空接收数据
        if(UART_TASK_STM_RX_Data_NUM >= 6){
           UART_TASK_STM_RX_Data_NUM=0;
           UART_TASK_STM_RX_Flag=false;}
     }
}
/**                                               
* @brief       STM32回传数据解析
* @param       
* @param       
* @retval      帧头【0xAA】+功能码+序号+时间【高八位】+时间【低八位】+帧尾【0xBB】
*/
uint16_t Det_Time = 0;//STM32检测时间
uint32_t ALLDet_Time[13]={0};//暂存全检测时间数值，数组0未使用
void UART_TASK_STM_ADRESS(void){
  Det_Time = (uint16_t)UART_TASK_STM_RX_Data[3]<<8 | UART_TASK_STM_RX_Data[4];
  //全检测返回值
  if(UART_TASK_STM_RX_Data[1] == 0x91 && page_num ==1){
     //假设数据正确，下一个状态依旧未检测完全
     Next_ESP_STATE = UART_TASK2_STM_RX;
     if(UART_TASK_STM_RX_Data[2] == 0x01){tft_PAGE1_TIM01((uint32_t)Det_Time);ALLDet_Time[1]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x02){tft_PAGE1_TIM02((uint32_t)Det_Time);ALLDet_Time[2]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x03){tft_PAGE1_TIM03((uint32_t)Det_Time);ALLDet_Time[3]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x04){tft_PAGE1_TIM04((uint32_t)Det_Time);ALLDet_Time[4]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x05){tft_PAGE1_TIM05((uint32_t)Det_Time);ALLDet_Time[5]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x06){tft_PAGE1_TIM06((uint32_t)Det_Time);ALLDet_Time[6]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x07){tft_PAGE1_TIM07((uint32_t)Det_Time);ALLDet_Time[7]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x08){tft_PAGE1_TIM08((uint32_t)Det_Time);ALLDet_Time[8]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x09){tft_PAGE1_TIM09((uint32_t)Det_Time);ALLDet_Time[9]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x0A){tft_PAGE1_TIM10((uint32_t)Det_Time);ALLDet_Time[10]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x0B){tft_PAGE1_TIM11((uint32_t)Det_Time);ALLDet_Time[11]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x0C){tft_PAGE1_TIM12((uint32_t)Det_Time);ALLDet_Time[12]=Det_Time;}
     else if(UART_TASK_STM_RX_Data[2] == 0x0D){Next_ESP_STATE = UART_TASK4_STM_DISPLAY;}//接收完毕 开始全部打印数据
     //数据指令未知 继续接收
     else{Next_ESP_STATE = UART_TASK2_STM_RX;}
  }
  //第1组跳闸线圈单独检测
  else if(UART_TASK_STM_RX_Data[1] == 0x92 && page_num ==2){
     //假设数据正确，下一个状态是小票打印机控制
     Next_ESP_STATE = UART_TASK4_STM_DISPLAY;
     if(UART_TASK_STM_RX_Data[2] == 0x01){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK1_A1OFF_BCON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x02){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK2_B1OFF_ACON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x03){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK3_C1OFF_ABON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x04){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK4_A1B1OFF_CON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x05){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK5_B1C1OFF_AON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x06){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK6_A1C1OFF_BON;}
     //数据指令未知 继续接收
     else{Next_ESP_STATE = UART_TASK2_STM_RX;}
  }
  //第2组跳闸线圈单独检测
  else if(UART_TASK_STM_RX_Data[1] == 0x93 && page_num ==3){
     //假设数据正确，下一个状态是小票打印机控制
     Next_ESP_STATE = UART_TASK4_STM_DISPLAY;
     if(UART_TASK_STM_RX_Data[2] == 0x01){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK7_A2OFF_BCON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x02){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK8_B2OFF_ACON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x03){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK9_C2OFF_ABON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x04){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK10_A2B2OFF_CON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x05){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK11_B2C2OFF_AON;}
     else if(UART_TASK_STM_RX_Data[2] == 0x06){tft_PAGE23_TIM((uint32_t)Det_Time);Next_PRINT_STATE=PRINT_TASK12_A2C2OFF_BON;}
     //数据指令未知 继续接收
     else{Next_ESP_STATE = UART_TASK2_STM_RX;}
  }
  else{
    Next_ESP_STATE = UART_TASK2_STM_RX;
  }
}
/**
 * @description: 将检测时间打印出来
 * @param {int} number
 * @return {*}
 */
void sendNumberAsGB2312(int number) {
   // 将数字转成字符串
   char numStr[12];  // 最多支持10位整数 + '\0'
   sprintf(numStr, "%d", number);
 
   Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));
   Serial1.write(PRINT_DETECT_TIME,sizeof(PRINT_DETECT_TIME));
   // 将字符串的每个字符（'0'~'9'）转为 GB2312 并通过 Serial.write 发出去
   for (int i = 0; numStr[i] != '\0'; i++) {
     char ch = numStr[i];   // '1'、'2'、'3' 等
     Serial1.write(ch);      // 直接写入即可，GB2312 与 ASCII 兼容
   }
   Serial1.write(PRINT_MS,sizeof(PRINT_MS));
   Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));
}

/**                                               
* @brief       小票打印机输出
* @param       
* @param       
* @retval     
*/
void UART_TASK_STM_DISPLAY(void){
  //全检测【小票打印机】
  if(page_num ==1){
    //打印模式显示
    TFT_MODE("PRINTING",BLUE);
    //检测时间大于0mS视为有效检测
    if(ALLDet_Time[1]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A1OFF_BCON,sizeof(PRINT_A1OFF_BCON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[1]);delay(Print_time);}
    if(ALLDet_Time[2]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B1OFF_ACON,sizeof(PRINT_B1OFF_ACON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[2]);delay(Print_time);}
    if(ALLDet_Time[3]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_C1OFF_ABON,sizeof(PRINT_C1OFF_ABON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[3]);delay(Print_time);}
    if(ALLDet_Time[4]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A1B1OFF_CON,sizeof(PRINT_A1B1OFF_CON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[4]);delay(Print_time);}
    if(ALLDet_Time[5]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B1C1OFF_AON,sizeof(PRINT_B1C1OFF_AON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[5]);delay(Print_time);}
    if(ALLDet_Time[6]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A1C1OFF_BON,sizeof(PRINT_A1C1OFF_BON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[6]);delay(Print_time);}
    if(ALLDet_Time[7]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A2OFF_BCON,sizeof(PRINT_A2OFF_BCON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[7]);delay(Print_time);}
    if(ALLDet_Time[8]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B2OFF_ACON,sizeof(PRINT_B2OFF_ACON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[8]);delay(Print_time);}
    if(ALLDet_Time[9]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_C2OFF_ABON,sizeof(PRINT_C2OFF_ABON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[9]);delay(Print_time);}
    if(ALLDet_Time[10]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A2B2OFF_CON,sizeof(PRINT_A2B2OFF_CON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[10]);delay(Print_time);}
    if(ALLDet_Time[11]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B2C2OFF_AON,sizeof(PRINT_B2C2OFF_AON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[11]);delay(Print_time);}
    if(ALLDet_Time[12]>0){Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A2C2OFF_BON,sizeof(PRINT_A2C2OFF_BON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(ALLDet_Time[12]);delay(Print_time);}
    //时间暂存数组清空
    for(uint8_t i=1;i<13;i++){ALLDet_Time[i]=0;}  
    TFT_MODE("SETTING",GREEN);
    tft_page_num_ALLWHITE();
    Next_ESP_STATE = UART_TASK0_HEAD; 
    MAIN_Next_State = Task_1_MAIN_KEYREAD;    
  }
  //单次检测【小票打印机】
  else{
    Current_PRINT_STATE = Next_PRINT_STATE;
    TFT_MODE("PRINTING",BLUE);
    switch(Current_PRINT_STATE)
    {
      case PRINT_TASK1_A1OFF_BCON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A1OFF_BCON,sizeof(PRINT_A1OFF_BCON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK2_B1OFF_ACON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B1OFF_ACON,sizeof(PRINT_B1OFF_ACON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK3_C1OFF_ABON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_C1OFF_ABON,sizeof(PRINT_C1OFF_ABON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK4_A1B1OFF_CON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A1B1OFF_CON,sizeof(PRINT_A1B1OFF_CON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK5_B1C1OFF_AON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B1C1OFF_AON,sizeof(PRINT_B1C1OFF_AON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK6_A1C1OFF_BON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A1C1OFF_BON,sizeof(PRINT_A1C1OFF_BON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK7_A2OFF_BCON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A2OFF_BCON,sizeof(PRINT_A2OFF_BCON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK8_B2OFF_ACON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B2OFF_ACON,sizeof(PRINT_B2OFF_ACON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK9_C2OFF_ABON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_C2OFF_ABON,sizeof(PRINT_C2OFF_ABON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK10_A2B2OFF_CON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A2B2OFF_CON,sizeof(PRINT_A2B2OFF_CON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK11_B2C2OFF_AON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_B2C2OFF_AON,sizeof(PRINT_B2C2OFF_AON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK12_A2C2OFF_BON:{Serial1.write(PRINT_HEAD,sizeof(PRINT_HEAD));Serial1.write(PRINT_A2C2OFF_BON,sizeof(PRINT_A2C2OFF_BON));Serial1.write(PRINT_TAIL,sizeof(PRINT_TAIL));sendNumberAsGB2312(Det_Time);Det_Time=0;}break;
      case PRINT_TASK_END:{;}break;
      default: break;            
    } 
    //单次检测后主程序恢复到按键可控制状态
    TFT_MODE("SETTING",GREEN);
    Next_ESP_STATE = UART_TASK0_HEAD; 
    MAIN_Next_State = Task_1_MAIN_KEYREAD; 
    }
}



/**
* @brief       查询STM32是否存在
* @param       uartx：串口2
* @param       baud：115200波特率
* @retval      STM32存在 返回true；STM32不存在返回false
*/
char Connect_STM32_Send_Data[6] = {0xAA,0x90,0x45,0x53,0x50,0xBB}; //初始化阶段 ESP发给STM的信息
char Connect_STM32_Get_Data[6]  = {0xAA,0x90,0x53,0x54,0x4D,0xBB}; //初始化阶段 STM应该发给ESP的信息
char Connect_STM32_Received_Singal_Data;
char Connect_STM32_Received_Data[6];
bool Connect_STM32_Send_Flag = true;     //数据发送标志位; true:可以发送  false：暂停发送
bool Connect_STM32_Received_Flag = false;//数据接收标志位; true:开始接收  false：停止接收
uint8_t Connect_STM32_Received_Num  = 0; //数据接收数量
bool uart_connect_stm32(void)
{
  //发送数据给STM32[单次]
  if(Connect_STM32_Send_Flag){
     Connect_STM32_Send_Flag = false;
     Serial2.write(Connect_STM32_Send_Data,6);}
  //等待接收STM32的回复 
  if(Serial2.available()){
        //Serial.print("true");
        Connect_STM32_Received_Singal_Data = Serial2.read();
        //帧头判断：开始接收数据
        if(Connect_STM32_Received_Singal_Data == 0xAA){Connect_STM32_Received_Flag =true;}
        //数据接收：有效字节数据存放于数组中
        if(Connect_STM32_Received_Flag){
           Connect_STM32_Received_Data[Connect_STM32_Received_Num] = Connect_STM32_Received_Singal_Data;
           Connect_STM32_Received_Num++;
        }
        //帧尾判断：停止接收数据
        if(Connect_STM32_Received_Singal_Data == 0xBB && Connect_STM32_Received_Flag==true){
           Connect_STM32_Received_Num=0;
           Connect_STM32_Received_Flag=false;
           //检测接收到的数据strncmp()
           if(!memcmp(Connect_STM32_Get_Data,Connect_STM32_Received_Data,6)){
               return true;
            }
        }
        //数据过长：清空接收数据
        if(Connect_STM32_Received_Num >= 6){
           Connect_STM32_Received_Num=0;
           Connect_STM32_Received_Flag=false;
        }
  }
  //每隔1000ms允许发送给STM32
  if(!Timeout_setting(0,1)) Connect_STM32_Send_Flag =true;
  //未与STM32建立通讯
  return false;
}
