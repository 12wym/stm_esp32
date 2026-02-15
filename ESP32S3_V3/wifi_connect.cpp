#include "key.h"
#include "timer.h"
#include "spi_menu.h"
#include "wifi_connect.h"
//WIFI账号
const char *ssid = "dlink-910";
//WIFI密码
const char *password = "octi.910";

WebServer server(80);
/**
* @brief       HTTP显示内容——根目录
* @param       无
* @retval      无
*/
void handelRoot(){
  //文本内容
  String HTML_TXT = "<!DOCTPYE html>\
  <html>\ 
  <head><meta charset='utf-8'></head>\
  <body>\
  Hello from ESP32S3!\
  </body>\
  </html>";
  //文本发送
  server.send(200, "text/html",HTML_TXT);
}
/**
* @brief       HTTP显示内容——未找到页面
* @param       无
* @retval      无
*/
void handleNotFound(){
  String message = "File Not Found\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }
  server.send(404, "text/plain", message);
}
/**
* @brief       HTTP显示内容——未找到页面
* @param       无
* @retval      无
*/
void handelKey(){
  String message = "\nESP32S3_KEY_STATE";
  message += "\nKEY1_STATE: ";
  message += String(digitalRead(KEY1));
  message += "\nKEY2_STATE: ";
  message += String(digitalRead(KEY2));
  message += "\nKEY3_STATE: ";
  message += String(digitalRead(KEY3));
  message += "\nKEY4_STATE: ";
  message += String(digitalRead(KEY4));
  message += "\nKEY5_STATE: ";
  message += String(digitalRead(KEY5));
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }
  server.send(200, "text/plain", message);
}

/**
* @brief       初始化wifi
* @param       无
* @retval      无
*/
void wifi_init()
{
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid,password);
  while(WiFi.status() != WL_CONNECTED && Timeout_setting(0,1)){
    /* LCD显示正在尝试连接WIFI */
    TFT_WIFI_DISCONNECT();
    delay(500);
  }
  if(WiFi.status() == WL_CONNECTED){
     //LCD显示已成功连接WIFI
     TFT_WIFI_CONNECT();
     //各种目录网址的文本内容
     server.on("/",handelRoot);
     server.on("/key",handelKey);
     //无效网址的文本内容
     server.onNotFound(handleNotFound);
     //启动
     server.begin();
  }
  //一直超时 则放弃联网
  else{TFT_WIFI_DISCONNECT();}
}
