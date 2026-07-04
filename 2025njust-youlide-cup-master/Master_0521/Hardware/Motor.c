#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "Motor.h"
#include "Delay.h"
#include "pid.h"
#include "main.h"
void Gpio_config()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitStructure.GPIO_Mode =  GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5|GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
//	GPIO_InitStructure.GPIO_Mode =  GPIO_Mode_Out_PP;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 |GPIO_Pin_15;
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
}


void L_go(u16 cont1)
{	
	GPIO_SetBits(GPIOA,GPIO_Pin_4);
	GPIO_ResetBits(GPIOA,GPIO_Pin_5);
	TIM2 -> CCR1 = cont1;//PA0引脚
}

void L_back(u16 cont1)
{
	
	
	GPIO_SetBits(GPIOA,GPIO_Pin_5);
	GPIO_ResetBits(GPIOA,GPIO_Pin_4);
	TIM2 -> CCR1 = cont1;
}

void R_go(u16 cont2)
{	GPIO_SetBits(GPIOA,GPIO_Pin_2);
	GPIO_ResetBits(GPIOA,GPIO_Pin_3);
	TIM2 -> CCR2 = cont2;
}



void R_back(u16 cont2)
{
TIM2 -> CCR2 = cont2;

	GPIO_SetBits(GPIOA,GPIO_Pin_3);
	GPIO_ResetBits(GPIOA,GPIO_Pin_2);
	
}




//void Motor_R(u16 Speed)
//{
//	R_go(Speed+35);
//	L_go(5);
//		//Delay_ms(2);
//	
//}

//void Motor_L(u16 Speed)
//{
//	L_go(Speed+35);
//	R_go(5);
//// Delay_ms(2);
//	
//}


//void Motor_Forword(u16 Speed)
//{

//	L_go(Speed);
//	R_go(Speed);
////	Delay_ms(20); 
//}

///*====================================
//函数	：后退
//参数	：Speed--占空比
//返回值	：无
//描述	：通过直接调整占空比来改变驱动速度
//====================================*/
//void Motor_Retreat(u16 Speed)
//{
//	R_back(Speed);
//	L_back(Speed);
////	Delay_ms(150);
//}

/*====================================
函数	：旋转（左右点击反方向转动）
参数	：fx 为1时，逆时针转动（左电机反转，右电机正转）
			 为0时，顺时针转动（左电机正转，右电机反转）
返回值	：无 
描述	：这里的	STARTER_SPEED, 为宏定义的初始化占空比参数，这里调用左右电机驱动
====================================*/
void Motor_Opposite(u16 fx)
{
	if(fx)
	{
		L_back(pid1(speed1,20));//pid1(speed1,9)
		R_go(pid2(speed2,20));

	}
	else
	{	L_go(pid1(speed1,30));
		R_back(pid2(speed2,30));//pid1(speed1,9)
	
	}
//	Delay_ms(150);
}

/*******
功  能：停止
形  参：无
返回值：无
说  明：这里调用左电机驱动和右电机驱动函数，
******/
void Motor_Stop(void)
{
	R_go(0);
	L_go(0);

}


