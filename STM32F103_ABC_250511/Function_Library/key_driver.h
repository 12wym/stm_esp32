#ifndef __KEY_DRVIVER_H__
#define __KEY_DRVIVER_H__

#include "initial_driver.h"

#define LED_CLK_ENABLE()	__HAL_RCC_GPIOA_CLK_ENABLE()
#define KEY_CLK_ENABLE()	__HAL_RCC_GPIOA_CLK_ENABLE()

#define LED_PIN  GPIO_PIN_7
#define KEY_PIN  GPIO_PIN_8

#define LED_GROUP  GPIOA
#define KEY_GROUP  GPIOA

#define KEY_Read	 HAL_GPIO_ReadPin(KEY_GROUP, KEY_PIN)

#define LED_Flip	HAL_GPIO_TogglePin(LED_GROUP, LED_PIN);
#define LED_ON		HAL_GPIO_WritePin(LED_GROUP, LED_PIN, GPIO_PIN_SET);
#define LED_OFF		HAL_GPIO_WritePin(LED_GROUP, LED_PIN, GPIO_PIN_RESET);

void KEY_Init(void);
void KEY_Test(void);

extern int start_flag;//¼±Í£±êÖ¾Î»

#endif

