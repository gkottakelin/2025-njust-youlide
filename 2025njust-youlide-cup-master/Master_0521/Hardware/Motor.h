#ifndef __MOTOR_H__
#define __MOTOR_H__

void L_go(u16 cont1);
void L_back(u16 cont1);
void R_go(u16 cont1);
void R_back(u16 cont1);
void Motor_Speed_Adjust(u16 Speed);
void Motor_L(u16 Speed);
void Motor_R(u16 Speed);
void Motor_Forword(u16 Speed);
void Motor_Retreat(u16 Speed);
void Motor_Opposite(u16 fx);
void Motor_Stop(void);
void Gpio_config(void);

#endif
