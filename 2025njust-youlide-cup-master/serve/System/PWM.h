#ifndef __PWM_H
#define __PWM_H

void PWM_Init(void);
void PWM_SetCompare2(uint16_t Compare);//竖直舵机
void PWM_SetCompare1(uint16_t Compare);//水平舵机
	

#endif
