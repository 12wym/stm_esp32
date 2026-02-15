#ifndef __KJ_DRVIVER_H__
#define __KJ_DRVIVER_H__

#include "initial_driver.h"

void KJ_Init(void);
void KJ_Test(void);
void KJ_ALL_OPEN(void);
void KJ_ALL_CLOSE(void);
void KJ_feedback(void);
int KJ_control(void);
void all_detection(void);

#define KJ_GROUP GPIOB

#define KJ_CLK_ENABLE() __HAL_RCC_GPIOB_CLK_ENABLE()

//#define KJ1_PIN GPIO_PIN_1
//#define KJ2_PIN GPIO_PIN_0
//#define KJ3_PIN GPIO_PIN_9
//#define KJ4_PIN GPIO_PIN_8
//#define KJ5_PIN GPIO_PIN_7
//#define KJ6_PIN GPIO_PIN_6
//#define KJ7_PIN GPIO_PIN_5
//#define KJ8_PIN GPIO_PIN_4
//#define KJ9_PIN GPIO_PIN_3

#define KJ1_PIN GPIO_PIN_0
#define KJ2_PIN GPIO_PIN_1
#define KJ3_PIN GPIO_PIN_9
#define KJ4_PIN GPIO_PIN_8
#define KJ5_PIN GPIO_PIN_7
#define KJ6_PIN GPIO_PIN_6
#define KJ7_PIN GPIO_PIN_5
#define KJ8_PIN GPIO_PIN_4
#define KJ9_PIN GPIO_PIN_3

#define KJ1_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ1_PIN)
#define KJ2_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ2_PIN)
#define KJ3_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ3_PIN)
#define KJ4_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ4_PIN)
#define KJ5_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ5_PIN)
#define KJ6_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ6_PIN)
#define KJ7_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ7_PIN)
#define KJ8_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ8_PIN)
#define KJ9_Flip	HAL_GPIO_TogglePin(KJ_GROUP, KJ9_PIN)

#define KJ1_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ1_PIN, GPIO_PIN_SET)
#define KJ2_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ2_PIN, GPIO_PIN_SET)
#define KJ3_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ3_PIN, GPIO_PIN_SET)
#define KJ4_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ4_PIN, GPIO_PIN_SET)
#define KJ5_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ5_PIN, GPIO_PIN_SET)
#define KJ6_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ6_PIN, GPIO_PIN_SET)
#define KJ7_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ7_PIN, GPIO_PIN_SET)
#define KJ8_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ8_PIN, GPIO_PIN_SET)
#define KJ9_ON		HAL_GPIO_WritePin(KJ_GROUP, KJ9_PIN, GPIO_PIN_SET)

#define KJ1_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ1_PIN, GPIO_PIN_RESET)
#define KJ2_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ2_PIN, GPIO_PIN_RESET)
#define KJ3_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ3_PIN, GPIO_PIN_RESET)
#define KJ4_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ4_PIN, GPIO_PIN_RESET)
#define KJ5_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ5_PIN, GPIO_PIN_RESET)
#define KJ6_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ6_PIN, GPIO_PIN_RESET)
#define KJ7_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ7_PIN, GPIO_PIN_RESET)
#define KJ8_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ8_PIN, GPIO_PIN_RESET)
#define KJ9_OFF		HAL_GPIO_WritePin(KJ_GROUP, KJ9_PIN, GPIO_PIN_RESET)

typedef enum 
{
	STATUS_HEAD,
	STATUS11,STATUS12,STATUS13,STATUS14,STATUS15,STATUS16,
	STATUS21,STATUS22,STATUS23,STATUS24,STATUS25,STATUS26,
	STATUS_TAIL,
}KJ_STATUS;

extern KJ_STATUS KJ_current_status,KJ_next_status;//继电器状态
extern uint8_t all_tx_buf[USART_REC_LEN];//全检测发送缓冲区
extern int row,col;//继电器数组行列
extern int all_row,all_col;//全检测数组行列

#endif

