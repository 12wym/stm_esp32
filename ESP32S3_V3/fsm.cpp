#include "key.h"
#include "fsm.h"
#include "stop.h"
#include "uart.h"
#include "timer.h"
#include "spi_menu.h"

enum MAIN_Task MAIN_State;
enum MAIN_Task MAIN_Next_State = Task_1_MAIN_KEYREAD;

void ESP32_FSM(void){
  STOP_DETECT();
  MAIN_State = MAIN_Next_State;
  switch(MAIN_State)
  {
    case Task_0_MAIN_HEAD:{
         
         }break;
    case Task_1_MAIN_KEYREAD:{
         KEY_ALL_READ_LOOP();
         }break;
    case Task_2_MAIN_ESPUART:{
         UART_STM_PRINT_LOOP();
         }break; 
    case Task_3_MAIN_StopDetect:{
         TFT_MAIN_StopDetect();
         }break;    
    default:{
         }break;
}
}
