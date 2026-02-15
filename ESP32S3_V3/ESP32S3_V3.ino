 /**
 ******************************************************************************
 * @file     
 * @author   
 * @version  V1.0
 * @date     
 * @brief    SPI_LCD实验
 ******************************************************************************
 * 硬件资源及引脚分配：
 * 1,   UART0 --> ESP32S3 IO
 *       TXD0 --> IO43
 *       RXD0 --> IO44
 * 2, SPI_LCD --> ESP32S3 IO
 *         CS --> IO09
 *        PWR --> IO10
 *        SDA --> IO11
 *        SCK --> IO12
 *        RST --> IO13
 *         WR --> IO14
 ******************************************************************************
 */
#include "key.h"
#include "fsm.h"
#include "uart.h"
#include "stop.h"
#include "timer.h"
#include "spilcd.h"
#include "spi_menu.h"
#include "demo_show.h"
#include "wifi_connect.h"
#include "alientek_logo.h"

/**
 * @brief    当程序开始执行时，将调用setup()函数，通常用来初始化变量、函数等
 * @param    无
 * @retval   无
 */
void setup() 
{
    pinMode(LED0,OUTPUT);  LEDON;
    
    uart_init(0,115200) ;  /* 串口0初始化 */
    uart_init(1,115200) ;  /* 串口1初始化 */
    uart_init(2,115200) ;  /* 串口2初始化 */
    timer_init();          /* Tim初始化  */
    /*     查询STM32是否存在【阻塞式】      */
    // while(uart_connect_stm32() == false); 
    lcd_init();            /* LCD初始化  */
    wifi_init();           /* WIFI初始化 */
    key_init();

    tft_page_alldet();
    //tft_page_close1();
    //tft_page_close2();
    //tft_page_stop();
    delay(500);
    LEDOFF;
}
/**
 * @brief    循环函数，通常放程序的主体或者需要不断刷新的语句
 * @param    无
 * @retval   无
 */
void loop() 
{
  ESP32_FSM();
}
