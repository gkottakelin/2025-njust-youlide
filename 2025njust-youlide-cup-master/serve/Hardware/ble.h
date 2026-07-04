#ifndef __BLE_H
#define __BLE_H
#include "stm32f10x.h"

void USART2_Init(void);
void ble_send(uint8_t* data,uint16_t len);
void send_string_to_ble(const char* str);
#endif
