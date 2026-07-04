#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "MPU6050.h"
#include "Math.h"
#include "HCSR04.h"
#include "timer.h"
#include "Usart.h"
#include "ble.h"
#include "stdio.h"

#include "vl53l0x.h"
#include "vl53l0x_gen.h"

#include "PWM.h"

uint8_t ID;								//定义用于存放ID号的变量
int16_t  AX=0, AY=0, AZ=0, GX=0, GY=0, GZ=0;
float a=0,AX1=0;			//定义用于存放各个数据的变量
int Distance_mm,Distance_m,Distance_m_p;
uint16_t vl_dis = 0;

uint16_t abc=0;

uint8_t speed=0;//要传递的速度
uint8_t real_speed;//蓝牙要发送的速度
//int LED;//主机循迹用的LED
const uint8_t* led_read; 
uint8_t final_cehui=0;
//speed==0&&LED==00000,代表小车到达终点，停车，开始进行测绘
//或者主机单独传一个代表到达终点的信号
uint8_t d;

///////////////////////////////////////////////
//超声波相关函数//
/*
uint64_t numlen(uint64_t num)//计算数字的长度
{
    uint64_t len = 1;        // 初始长度为1
    for(; num > 9; ++len)    // 判断num是否大于9，否则长度+1
        num /= 10;	         // 使用除法进行运算，直到num小于1
    return len;              // 返回长度的值
}


void show_distance(void)
{
		Distance_mm=sonar_mm();			//获取距离测量结果，单位毫米（mm）		
		Distance_m=Distance_mm/1000;	//转换为米（m）为单位，将整数部分放入Distance_m
		Distance_m_p=Distance_mm%1000;	//转换为米（m）为单位，将小数部分放入Distance_m_p
		OLED_Clear_Part(2,1,16);			//将OLDE屏第2行清屏
		OLED_ShowNum(2, 1,Distance_m,numlen(Distance_m));	//显示测量结果的整数部分
		OLED_ShowChar(2, 1+numlen(Distance_m), '.');		//显示小数点
		if(Distance_m_p<100){								//判断是否小于100毫米
			OLED_ShowChar(2, 1+numlen(Distance_m)+1,'0');								//因为单位是米，所以小于10cm时要加0
			OLED_ShowNum(2, 1+numlen(Distance_m)+2,Distance_m_p,numlen(Distance_m_p));	//显示测量结果的小数部分
			OLED_ShowChar(2, 1+numlen(Distance_m)+2+numlen(Distance_m_p), 'm');			//显示单位
		}else																			// https://blog.zeruns.tech
		{
			OLED_ShowNum(2, 1+numlen(Distance_m)+1,Distance_m_p,numlen(Distance_m_p));	//显示测量结果的小数部分
			OLED_ShowChar(2, 1+numlen(Distance_m)+1+numlen(Distance_m_p), 'm');			//显示单位
		}
		OLED_Clear_Part(3,1,16);			//将OLDE屏第3行清屏
		OLED_ShowNum(3, 1,Distance_mm,numlen(Distance_mm));		//显示单位为毫米的距离结果
		OLED_ShowString(3, 1 + numlen(Distance_mm), "mm");
		Delay_ms(300);						//延时300毫秒

}
*/
/////////////////////////////////////////

// float转字节数组


void float_to_bytes(float val, uint8_t* buf)
{
    uint8_t* p = (uint8_t*)&val;
    for (int i = 0; i < 4; i++) buf[i] = p[i];
}

// 字节数组转float
uint8_t* pp;
float bytes_to_float(uint8_t* buf)
{
    static float val;
    pp = (uint8_t*)&val;
    for (int i = 0; i < 4; i++) pp[i] = buf[i];
    return val;
}

uint8_t send_data_buf[16] = {0};  // 总长度可根据需要修改
void send_data(void)				//从机向主机发送
{
    
    send_data_buf[0] = 0xAA;

    // 发送 float AX1 -> 4 字节
    float_to_bytes(AX1, &send_data_buf[1]);

    // 发送 int Distance_mm -> 2 字节（16位整数）
    send_data_buf[5] = (uint8_t)(vl_dis >> 8);
    send_data_buf[6] = (uint8_t)(vl_dis & 0xFF);

    // 可以按需再加其他字段

    send_data_buf[15] = 0xBB;  // 包尾
    u1_send(send_data_buf, sizeof(send_data_buf));
}


//////////////////////////
uint8_t ble_send_data_buf[16]={0};
void ble_send_data(void)
{
//	ble_send_data_buf[0]=0xAA;
//	
//	float_to_bytes(AX1, &ble_send_data_buf[1]);
//	
//	ble_send_data_buf[5] = (uint8_t)(vl_dis >> 8);
//    ble_send_data_buf[6] = (uint8_t)(vl_dis & 0xFF);
//	
//	ble_send_data_buf[7] = (uint8_t)(speed*2/3);
//	
//	ble_send_data_buf[8] = (uint8_t)(d);

//	ble_send_data_buf[15] = 0xBB;
//	ble_send(ble_send_data_buf, sizeof(ble_send_data_buf));
	
//	printf( "角度：%.2f\r\n",AX1);

	printf("坡长：%i\n",(int)(d));
	printf("坡角：%.2f\r\n",(float)(AX1));
	
	printf("距离：%ut\n",(uint16_t)(vl_dis));
	printf("速度：%i\n",(int)(speed*2/3));
}



/////////////////舵机测绘
void shuipin_SetAngle(float Angle)		//水平舵机角度换算
{
	PWM_SetCompare1(Angle / 180 * 2000 + 500);	//设置占空比
												//将角度线性变换，对应到舵机要求的占空比范围上
}


void shuzhi_SetAngle(float Angle)		//竖直舵机角度换算
{
	PWM_SetCompare2(Angle / 180 * 2000 + 500);	//设置占空比
												//将角度线性变换，对应到舵机要求的占空比范围上
}


void OLED_sekuai(uint8_t x,uint8_t y)
{
	y=y*8;
	OLED_SetCursor(x,y);//x:0-7//y:0-127
	int i=0;
	for (i = 0; i < 8; i++)
	{
		OLED_WriteData(0xFF);			//显示上半部分内容
	}
}


extern VL53L0X_Dev_t vl53l0x_dev;
uint16_t loop_count = 0;


uint8_t shuzhi_cehui=0;
uint8_t shuipin_cehui=0;


int main(void)
{
	static uint16_t endline_judge_time = 0;
	/////////////
	uint8_t data;
	uint8_t len;
	uint16_t word;
	uint8_t data1;
	static char buf[VL53L0X_MAX_STRING_LENGTH];//测试模式字符串字符缓冲区
	VL53L0X_Error Status=VL53L0X_ERROR_NONE;//工作状态
	u8 mode=2; //0：默认；1：高精度；2：长距离；3：高速度
	led_read = get_lED();
	////////////////////////////////
	/*模块初始化*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	OLED_Init();		//OLED初始化
	MPU6050_Init();		//MPU6050初始化
//HC_SR04_Init();
//	Timer_Init();
	USART1_Init();
	USART2_Init();
	PWM_Init();
	
	/*显示ID号*/
//	OLED_ShowString(1, 1, "ID:");		//显示静态字符串
	ID = MPU6050_GetID();				//获取MPU6050的ID号
//	OLED_ShowHexNum(1, 4, ID, 2);		//OLED显示ID号
	
	shuipin_SetAngle(80);
	shuzhi_SetAngle(80);
	
	
	
	if(vl53l0x_init(&vl53l0x_dev))     //vl53l0x初始化
	 {
//		printf("VL53L0X_Init Error!!!\r\n");
		Delay_ms(200);
	 }
	 else
	 {
//		 printf("VL53L0X_Init OK\r\n");
		 
		 VL53L0X_RdByte(&vl53l0x_dev,0xC0,&data);
//		 printf("regc0 = 0x%x\n\r",data);
		
		 VL53L0X_RdByte(&vl53l0x_dev,0xC1,&data1);
//		 printf("regc1 = 0x%x\n\r",data1);
		 
		 VL53L0X_RdByte(&vl53l0x_dev,0xC2,&len);
//		 printf("regc2 = 0x%x\n\r",len); 
		 
		 Status = VL53L0X_WrByte(&vl53l0x_dev,0x51,0x12);
		 VL53L0X_RdByte(&vl53l0x_dev,0x51,&len);  //高四位没法读出来
//		 printf("reg51 = 0x%x\n\r",len);
		 
		 Status = VL53L0X_WrWord(&vl53l0x_dev,0x62,0x9e12);
		 VL53L0X_RdWord(&vl53l0x_dev,0x62,&word);
//		 printf("reg61 = 0x%x\n\r",word);
	 }
	
	 int set_mode_sta=vl53l0x_set_mode(&vl53l0x_dev,mode);

	
	while (1)
	{
		//降频到100hz 陀螺仪也不需要读很快
		OLED_Clear();
		
		
		if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)==1)
		{
			final_cehui=1;
		}
		
		
		
		if(loop_count % 10 == 0)
		{
			//获取MPU6050的数据
			AX1=-AX/22;
			MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);
			a=(float)AX;
			a=a/2000;
			AX1=asin(a);
			AX1=AX1*180/3.1415;
			AX1=-AX1;
			OLED_ShowString(1,1,"angle:");
			OLED_ShowSignedNum(1,7,AX1,4);
			OLED_ShowString(2,1,"SPEED:");
			OLED_ShowSignedNum(2,7,(int)(speed*2/3),4);
			OLED_ShowString(3,1,"Distance:");
			OLED_ShowSignedNum(3,10,(int16_t)vl_dis,5);
	//		show_distance();
			
			OLED_ShowNum(2,1,abc,4);
		}
		if(loop_count % 50 == 0)
		{
			Status = vl53l0x_start_single_test(&vl53l0x_dev,&vl53l0x_data,buf);//执行一次测量
			if(Status==VL53L0X_ERROR_NONE)
				vl_dis=Distance_data;
			else
			{
				vl_dis=0;
				vl53l0x_init(&vl53l0x_dev);
				Delay_ms(100);
				vl53l0x_set_mode(&vl53l0x_dev,mode);
			}
			send_data();
			ble_send_data();
		}
		//每秒发100次，这里的问题是更新比发送慢，数据其实会延后，但发快了，滤波其实也没效果，相邻两次是重复的数据。
//		if(loop_count % 999 == 0)
//		{
//			OLED_Clear();
//		}
		
		if(++loop_count>1000) 
			loop_count = 0;
		abc=abc+1;
		Delay_ms(1);
		//到终点跳下一个循环！！
		
		//如果停的准中间不会误判的话直接break，不等judge了
		//if(speed == 0 && *led_read == 00000)
		//	break;
//		if(speed == 0 && *led_read == 00000)
//		{
//			endline_judge_time++;
//			if(endline_judge_time>10)
//				break;
//		}
//		else 
//		{
//			endline_judge_time = 0;
//		}
	
		final_cehui=get_final_adjust();
		speed=speed_get();
		d=d_get();
		
	
		while(final_cehui==1)//到达终点，开始测绘//主机还差一个检测终点的函数，目前检测到00000为前进，因为起始点也是一条黑线
		{	//初始化舵机角度							//还不知道超车回原道路的运行情况，不敢把LED的判定方式写死
			shuipin_SetAngle(40);//水平方向扫描16*5°（40->120）
			shuzhi_SetAngle(40);//竖直方向扫描16*5°（40->120）
			
			OLED_Clear();
			
			int cehui_panduan=0;
				
			for(int shuzhi=0;shuzhi<=15;shuzhi=shuzhi+1)//计算时利用shuzhi*4+50
			{																		//精度要求更高的话可以再改乘数
				for(int shuipin=0;shuipin<=15;shuipin =shuipin+1)//shuipin*4+50		//这样就可以按照shuipin,shuzhi来进行OLED的屏幕显示了
				{															//至于要不要把数据用蓝牙发一下......
					shuzhi_SetAngle(shuzhi*4+50);
					shuipin_SetAngle(shuipin*4+50);
						
					shuzhi_cehui=shuzhi	;
					shuipin_cehui=shuipin ;
					
					if(shuzhi ==8)
					{
						OLED_Clear();
					}
					if(shuzhi>=8)
					{
						shuzhi=shuzhi-8;
					}
					
					for(int i=0;i<=2;i=i+1)//测量三次distance，确定是测绘物体还是噪声//不是很确定有没有这个必要
						{
								Status = vl53l0x_start_single_test(&vl53l0x_dev,&vl53l0x_data,buf);//执行一次测量
							if(Status==VL53L0X_ERROR_NONE)
								vl_dis=Distance_data;
							else
								vl_dis=0;
							
							if(Distance_data<1000)
								{
									cehui_panduan=cehui_panduan+1;
								}
							Delay_ms(200);
						}
					
					if(cehui_panduan>=2)//认为确实有物体
						{
							//OLED在shuzhi行，shuipin列显示一个点（什么都行，能看出来就行）
							
							OLED_sekuai(shuzhi_cehui , shuipin_cehui);
						}
					cehui_panduan=0;
					
				}
			
			}
		}
	
	}
}
