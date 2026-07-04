#ifndef __USART_H
#define __USART_H
#include "stm32f10x.h"

void USART1_Init(void);
void master_usart1_send(uint8_t* data,uint16_t len);
#endif
