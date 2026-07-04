#ifndef __USART_H
#define __USART_H
#include "stm32f10x.h"

void USART1_Init(void);
void u1_send(uint8_t* data,uint16_t len);
const uint8_t * get_lED(void);
uint8_t get_final_adjust(void);
uint8_t d_get(void);
uint8_t speed_get(void);
#endif
