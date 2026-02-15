#ifndef __WIFI_CONNECT_H
#define __WIFI_CONNECT_H

#include <WiFi.h>
#include <WebServer.h>
#include "spilcd.h"
//声明外部对象【使得.ino主函数可调用以下变量】
extern WebServer server;  


/* 函数声明 */
void wifi_init();   /* wifi初始化函数 */

#endif
