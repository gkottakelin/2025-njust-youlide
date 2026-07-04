#include "stm32f10x.h"   
#include "stdio.h"
#include <stdlib.h>

// Device header
#include "Delay.h"
#include "PWM.h"
#include "Motor.h"
#include "Track.h"
#include "Encoder.h"
#include "Encoder2.h"
/* USER CODE BEGIN Includes */
#include "OLED.h"
#include "pid.h"
#include "math.h"
#include "Usart.h"
#include "timer.h"

#include "dis_filter.h"

int16_t speed1=0,speed2=0;
float speed=0;
int m;
float D1=0;
uint8_t KeyNum;  
int16_t AX, AY, AZ, GX, GY, GZ;
float AA,BB,AX1,AX2;
uint8_t ID;								

float AX0;			//当AX0为正时赋值给AX1，负时赋值给AX2

int16_t CCR1,CCR2;
uint16_t loop_count = 0;
const uint16_t* filter_distance;


int shangpojiance=0;		
int xiapojiance=0;
int shangxiapo_finish=0;		//在主函数判断
	
int follow=0;				//在循迹里判断
u16 LED1=11111;

int final_cehui_start=0;


uint16_t wait_over_take_count = 0;
uint8_t over_take_flag = 0, over_take_over = 0;

int shangpojiance_get(void)
{
	return shangpojiance;
}

int xiapojiance_get(void)
{
	return xiapojiance;
}

int shangxiapo_finish_get(void)
{
	return shangxiapo_finish;
}

int final_cehui_start_get(void)
{
	return final_cehui_start;
}


int main(void)
{
	int16_t abc=0;
	int16_t zhouqi=0;
	//初始化部分
	Track_Init(); 
//	Key_Init();	
	PWM_Init();
	OLED_Init();
	Encoder_Init();
	Encoder2_Init();
	Gpio_config();
//	Timer_Init();
//	MPU6050_Init();
	USART1_Init();
	
	GPIO_ResetBits(GPIOA,GPIO_Pin_2);

	filter_distance = get_filter_dis();
	Delay_ms(200);
	
	while (1)
	{
		
		follow=follow_get();
		LED1=LED_get();
		
		if(loop_count % 2 == 0)
		{
//		KeyNum=Key_GetNum();
			speed1 = Encoder_Get();
			speed2 = Encoder2_Get();	
//		这里的速度实际指每一次读取时编码器的读取次数，编码器一圈读取390次，轮子一圈大约22cm
			OLED_ShowString(1,1,"KZ076");
			OLED_ShowNum(1,8,abc,6);
			OLED_ShowSignedNum(2,1,speed1,2);
			OLED_ShowSignedNum(2,5,speed2,2);
			speed=(((float)speed1+(float)speed2)/8/390)*22;
			OLED_ShowSignedNum(2,8,speed/6,2);
//		//这里的speed实际指每次读取间隔之间轮子滚动的距离		
			AX0=yaw_angle;		
			
			if(AX0>5)
			{
				shangpojiance=1;
			}
			if(AX0<-7)
			{
				xiapojiance=1;
			}
			if(shangpojiance ==1&&xiapojiance ==1)
			{
				if(AX0>-4&&AX0<4)
				{
					shangxiapo_finish=1;
				}
			}									//经历上下坡并回到平地
			if(shangxiapo_finish==1&&follow==1&&LED1==0)//经历过上下坡、跟车、LED=00000
			{
				final_cehui_start=1;
			}
			
			if(final_cehui_start==1)
			{
				GPIO_SetBits(GPIOA,GPIO_Pin_2);
			}
			if(final_cehui_start==0)
			{
				GPIO_ResetBits(GPIOA,GPIO_Pin_2);
			}
			OLED_ShowSignedNum(4,8,final_cehui_start,6);
			
			if(AX0>0)
			{
				AX1=AX0;
			}
			if(AX0<0)
			{
				AX1=-AX0;
			}
			
			if(AX1<5)
			{
				D1=0;
			}
			if(AX1>8)
			{
				D1 = D1 + speed;
			}
//			AX2=-AX;AX1=-AX;
//			AA=(double)AX1;
//			BB=(double)AX2;
//			AA=AA/2000;
//			BB=BB/2000;
						
//			D11 = D1/85;
//			D22 = D2/85;
			OLED_ShowNum(3, 1, AX1, 2);					//前后倾斜角
			OLED_ShowNum(3, 4, D1, 3);										//上下坡长度
		}
/*
		*/
		//每秒20次滤波距离
		if(loop_count % 50 ==0)
		{
			distance_filter();
			OLED_ShowNum(4,1,*filter_distance,5);
		}		
		
		//每秒发10次给从机
		if(loop_count % 100 == 0)
		{
			int val = Track_State();  // 形如 10110 的十进制伪二进制

			// 提取每一位
			uint8_t d1 = (val / 10000) % 10;
			uint8_t d2 = (val / 1000)  % 10;
			uint8_t d3 = (val / 100)   % 10;
			uint8_t d4 = (val / 10)    % 10;
			uint8_t d5 = (val / 1)     % 10;
			
			// 打包到数组
			uint8_t trackdata[16] = {0xaa, final_cehui_start,(uint8_t)(speed),0,0,0,0, 0,
														0,  0,   0,  0,  0,  0,  0, 0xbb};

			// 调用统一发送函数
			master_usart1_send(trackdata, 16);
		}
		
//		Track_Adjust((int16_t)AX1, *filter_distance);
		abc = abc+1;
		zhouqi =zhouqi +1;

//		follow=1;
 		if( follow&&Track_State()==11111&&over_take_flag==0&&(*filter_distance)>=500)//等待跟车一会儿，且还没有完成超车
		{
			over_take_flag=1;
			L_go(60);R_go(10);
			Delay_ms(500);
			L_go(40);R_go(40);
			Delay_ms(700);
			L_go(10);R_go(60);
			Delay_ms(500);
			while(Track_State()==11111)
			{
				L_go(55);R_go(60);
			}
			
		}
		else
		{
			Track_Adjust((int16_t)AX1, *filter_distance);
		}
		
		
		if(++loop_count>1000) loop_count = 0;
		Delay_ms(1);
	}
}

//int16_t speed1_Get(void)
//{
//	int16_t Temp;
//	Temp = speed1;
//	return Temp;
//}
//int16_t speed2_Get(void)
//{
//	int16_t Temp;
//	Temp = speed2;
//	return Temp;


