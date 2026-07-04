#ifndef __TRACK_H__
#define __TRACK_H__

#include "stm32f10x.h"
#include "Motor.h"
//extern int16_t speed1,speed2;
void Track_Init(void);
int Track_State(void);

void Track_Adjust(int16_t AX_input, uint16_t dis_input);


int follow_get(void);
u16 LED_get(void);

#endif
