#include "stm32f10x.h"                  // Device header
#include "stdio.h"
#include "Motor.h"
#include "PWM.h"
#include "OLED.h"
#include "pid.h"
#include "main.h"
#include "Delay.h"
#include "main.h"

//uint16_t tar1=36,tar2=36;
int16_t tar1=40,tar2=40;

u16 LED;
float tar_follow_1=10;
int16_t tar_follow;
int distance_mm1;
float distance_tar;
float distance_err,last_distance_err;
int16_t AX_now;


float speed_get;
float d_follow;


int shangpojiance1=0;		
int xiapojiance1=0;
int shangxiapo_finish1=0;		//在主函数判断
	
int follow1=0;				//在循迹里判断

int final_cehui_start1=0;


int follow_get(void)
{
	return follow1;
}

u16 LED_get(void)
{
	return LED;
}



void Track_Init(void)//初始化
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	GPIO_InitTypeDef GPIO2_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO2_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO2_InitStructure);
	
	GPIO_ResetBits(GPIOB,GPIO_Pin_5);
}

/*====================================
函数	：传感器状态打包函数
参数	：LED1~LED5
返回值	：LED
描述	：通过读取五个传感器的引脚状态
		 ，然后进行参数转换成一个，传输
		 到下一个调整函数
====================================*/
int Track_State(void)
{
	u16 LED_1, LED_2, LED_3, LED_4, LED_5,LED;
	LED_1 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12);
	LED_2 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13);
	LED_3 = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_10);
	LED_4 = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_11);
	LED_5 = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_12);
	LED = (LED_1 * 10000) + (LED_2 * 1000)+ (LED_3 * 100) + (LED_4 * 10) + LED_5;
	return (LED);
}



/*====================================
函数	：运动轨迹调整函数
参数	：无
返回值	：无
描述	：通过检测引脚的状态确定此时距离
		 黑线的情况，同时做出相应命令
====================================*/

void Track_Adjust(int16_t AX_input, uint16_t dis_input)
{
	LED = Track_State();
	
	AX_now = AX_input;		//读取当前角度
	distance_mm1 = dis_input;		//读取当前距离
	
	//读取检测位
	shangpojiance1=shangpojiance_get();
	xiapojiance1=xiapojiance_get();
	shangxiapo_finish1=shangxiapo_finish_get();
	final_cehui_start1=final_cehui_start_get();
	
	distance_tar = 300;
	last_distance_err = distance_err;
	distance_err = distance_tar-distance_mm1;
	if(final_cehui_start1==1)
	{
		L_go(0);R_go(0);
	}

	
	//跟车状态
	if(distance_mm1<350 &&shangxiapo_finish1==1&&final_cehui_start1!=1)//不处于上下坡且前方有障碍时进入跟车
	{
		
		//跟车基础目标速度20
		follow1=1;
		//pid更正跟车目标速度
		tar_follow_1=tar_follow_1-0.012*distance_err;
		
		if(tar_follow_1>30)
		{
		tar_follow_1=30;
		}
		if(tar_follow_1<=1)
		{tar_follow_1=1;}	
		tar_follow=(int16_t)tar_follow_1;
		//按照跟车速度和led进行的循迹
		switch (LED)
		{	//左speed；右边speed2
			case 00000: {L_go(pid1(speed1,tar_follow));R_go(pid2(speed2,tar_follow));break;}
//			case 00000: {L_go(100);R_go(100);break;}
			case 11111: {L_go(pid1(speed1,tar_follow));R_go(pid2(speed2,tar_follow));break;}//
			case 110://00100
			case 10010:
			case 10110:
			case 1:  //00001
			case 101://11101
			case 11://00011
			case 10://00010
			case 10011: {L_go(pid1(speed1,0.3*tar_follow));R_go(pid2(speed2,0.7*tar_follow));break;}//左偏1级
			case 10111: {L_go(pid1(speed1,0.25*tar_follow));R_go(pid2(speed2,0.75*tar_follow)); break;}//左偏2级
			case 111:	{L_go(pid1(speed1,0.2*tar_follow));R_go(pid2(speed2,0.8*tar_follow)); break;}//左偏3级//00111
			case 1111:	{L_go(pid1(speed1,0.1*tar_follow));R_go(pid2(speed2,0.9*tar_follow));break;}//左偏4级//01111
			case 1100://00110
			case 1001://01001
			case 1101://01101
			case 10000:
			case 10100:
			case 11000:
			case 11001: {R_go(pid2(speed2,0.3*tar_follow));L_go(pid1(speed1,0.7*tar_follow));break;}//右偏1级
			case 11101: {R_go(pid2(speed2,0.25*tar_follow));L_go(pid1(speed1,0.75*tar_follow));break;} //右偏2级
			case 11100:	{R_go(pid2(speed2,0.2*tar_follow));L_go(pid1(speed1,0.8*tar_follow));break;} //右偏3级
			case 11110: {R_go(pid2(speed2,0.1*tar_follow));L_go(pid1(speed1,0.9*tar_follow));break;} //右偏4级
			case 1110:
			case 10101:
			case 10001:
			case 100: 	{L_go(pid1(speed1,tar_follow));R_go(pid2(speed2,tar_follow));break;}//正常  00100
			case 11011:	{L_go(pid1(speed1,tar_follow));R_go(pid2(speed2,tar_follow));break;} //正常
			
			default: 		{L_go(pid1(speed1,tar1));R_go(pid2(speed2,tar2));break;} 
		}
	
	}	
	
	
//	OLED_ShowSignedNum(3,1,LED ,5);
	
	//正常循迹走线
	if(distance_mm1>350&&final_cehui_start1!=1)//普通循迹
	{
		switch (LED)
		{	//左speed；右边speed2
			case 00000: 
			{L_go(pid1(speed1,tar1));R_go(pid2(speed2,tar2));break;}
//			case 00000: {L_go(100);R_go(100);break;}
			case 11111: {L_go(pid1(speed1,tar1));R_go(pid2(speed2,tar2));break;}//
			case 110://00100
			case 10010:
			case 10110:
			case 1:  //00001
			case 101://11101
			case 11://00011
			case 10://00010
			case 10011: {L_go(pid1(speed1,20));R_go(pid2(speed2,58));break;}//左偏1级
			case 10111: {L_go(pid1(speed1,19));R_go(pid2(speed2,63)); break;}//左偏2级
			case 111:	{L_go(pid1(speed1,18));R_go(pid2(speed2,65)); break;}//左偏3级//00111
			case 1111:	{L_go(pid1(speed1,15));R_go(pid2(speed2,68));break;}//左偏4级//01111
			case 1100://00110
			case 1001://01001
			case 1101://01101
			case 10000:
			case 10100:
			case 11000:
			case 11001: {R_go(pid2(speed2,18));L_go(pid1(speed1,62));break;}//右偏1级
			case 11101: {R_go(pid2(speed2,16));L_go(pid1(speed1,64));break;} //右偏2级
			case 11100:	{R_go(pid2(speed2,15));L_go(pid1(speed1,65));break;} //右偏3级
			case 11110: {R_go(pid2(speed2,13));L_go(pid1(speed1,67));break;} //右偏4级
			case 1110:
			case 10101:
			case 10001:
			case 100: 	{L_go(pid1(speed1,tar1));R_go(pid2(speed2,tar2));break;}//正常  00100
			case 11011:	{L_go(pid1(speed1,tar1));R_go(pid2(speed2,tar2));break;} //正常
			
			default: 	{L_go(pid1(speed1,tar1));R_go(pid2(speed2,tar2));break;} 
		}

	}
//OLED_ShowNum(1,1,LED,5);
}
	
//	
//	if(mc>6001)
//	{
//		
//		
//		mc=0;
//		
//		R_back(80);
//		L_go(80);
//	  Delay_ms(400);
//	
//		
//		
//	}
	
	
	


	
