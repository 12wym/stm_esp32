#include "key.h"
#include "fsm.h"
#include "stop.h"
#include "uart.h"
#include "timer.h"
#include "spilcd.h"
#include "spi_menu.h"

//急停检测函数
void STOP_DETECT(){
     if(STOP_PRESS_FLAG){MAIN_Next_State = Task_3_MAIN_StopDetect;}
}

//急停状态机函数
void TFT_MAIN_StopDetect(void){
  //显示屏显示
  tft_page_stop();
  //信息打印
  Print_Stop();
  while(1){
    //实时判断是否急停状态解除
    if(digitalRead(STOP_KEY) == 1){
       LED_delay(100);
       if(digitalRead(STOP_KEY) == 1){
          STOP_PRESS_FLAG = false;
          MAIN_Next_State = Task_1_MAIN_KEYREAD;
          DATA_Clear();
          tft_page_alldet();
          break;}
    }
    }
}

//参数复位函数
void DATA_Clear(void){
page_num=1;
page_dot=1;
err_time=1;
KEY_Press_Val=0;
Next_ESP_STATE = UART_TASK0_HEAD;
}


//小票打印机输出内容  装置状态：急停键被按下
char PRINT_STOP_TIPS[22] = {0xD7,0xB0,0xD6,0xC3,0xD7,0xB4,0xCC,0xAC,0xA3,0xBA,0xBC,0xB1,0xCD,0xA3,0xBC,0xFC,0xB1,0xBB,0xB0,0xB4,0xCF,0xC2};
//小票打印 急停打印函数
extern uint32_t ALLDet_Time[13];
void Print_Stop(void){
  Serial1.write(PRINT_STOP_TIPS,sizeof(PRINT_STOP_TIPS));delay(Print_time);
    //以下打印是为了，当全检测状态下 按下急停按键，可将之前检测的数据打印出来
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
}
