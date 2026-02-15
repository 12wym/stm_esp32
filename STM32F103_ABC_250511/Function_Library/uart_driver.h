#ifndef __UART_DRVIVER_H__
#define __UART_DRVIVER_H__

#include "initial_driver.h"

#define KJ_CNT 6

extern int all_cycle_cnt;

void tx_send(void);
void custom_tx_send(uint8_t tx_cnt);
void KJ_tx_send(void);
void init_tx_send(void);
void all_tx_send(void);
void all_final_tx_send(void);
	
#endif

