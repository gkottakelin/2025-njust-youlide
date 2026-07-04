#include "stm32f10x.h"                  // Device header

#include "PWM.h"

void PWM_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;			//GPIO配置结构体定义
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;	//TIM配置结构体定义
	TIM_OCInitTypeDef TIM_OCInitStructure;//

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 , ENABLE);							//使能定时器时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |  RCC_APB2Periph_AFIO, ENABLE);	//使能GPIO外设和AFIO复用功能模块时钟
	
	//配置IO口模式
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;															  //复用推挽输出
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 ;//配置输出引脚
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;														  //设定引脚速率
	GPIO_Init(GPIOA,&GPIO_InitStructure);																	  //根据结构体参数初始化GPIOA
//这里的PB0,PB1好像没有用于输出	
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;			//复用推挽输出
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;	//配置GPIO端口
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//设定引脚速率
//	GPIO_Init(GPIOB,&GPIO_InitStructure);					//根据结构体参数初始化GPIOB
	
	
	TIM_DeInit(TIM2);	//初始化TIM2
	
	//配置时基单元 ————初始化TIM2的计数模式，分频值，重装载值等
	//公式：PWM频率   = CK_PSC / (PSC + 1) / (ARR + 1)
	//		PWM占空比 = CCR    / (ARR + 1)
	//		PWM分辨率 = 1      / (ARR + 1)
	TIM_TimeBaseStructure.TIM_Period = 100-1;				//重装载值ARR（设置下一个更新时间后，嵌入自动重装载寄存器的值）
	TIM_TimeBaseStructure.TIM_Prescaler = 36 - 1;			//预分频器PSC
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;			//时钟切割
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;		//TIM向上计数模式
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);					//使用结构体参数初始化TIM2

	
	//配置输出比较单元
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;				//选择定时器模式：TIM脉冲宽度调制模式2（模式二：计数时当计数器值超过设定值时输出有效电平，低于时输出无效电平）                          
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;	//比较输出使能
	TIM_OCInitStructure.TIM_Pulse = STARTER_SPEED;					//比较寄存器的值CCR
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;		//输出极性：TIM输出比较极性高（高电平是有效电平，还是低电平是有效电平）

	//使用结构体参数初始化TIM2输出PWM波形
	TIM_OC1Init(TIM2,&TIM_OCInitStructure);
	TIM_OC2Init(TIM2,&TIM_OCInitStructure);



	
	TIM_Cmd(TIM2,ENABLE);	//使能TIM2

}

//void PWM_Init(void)
//{
//	/*开启时钟*/
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);			//开启TIM2的时钟
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);			//开启GPIOA的时钟
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
//	
//	/*GPIO初始化*/
//	GPIO_InitTypeDef GPIO_InitStructure;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_0;
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOA, &GPIO_InitStructure);							//将PA1引脚初始化为复用推挽输出	
//																	//受外设控制的引脚，均需要配置为复用模式
//	
//	/*配置时钟源*/
//	TIM_InternalClockConfig(TIM2);		//选择TIM2为内部时钟，若不调用此函数，TIM默认也为内部时钟
//	
//	/*时基单元初始化*/
//	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
//	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
//	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式，选择向上计数
//	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;				//计数周期，即ARR的值
//	TIM_TimeBaseInitStructure.TIM_Prescaler = 36 - 1;				//预分频器，即PSC的值
//	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;            //重复计数器，高级定时器才会用到
//	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);             //将结构体变量交给TIM_TimeBaseInit，配置TIM2的时基单元
//	
//	/*输出比较初始化*/ 
//	TIM_OCInitTypeDef TIM_OCInitStructure;							//定义结构体变量
//	TIM_OCStructInit(&TIM_OCInitStructure);                         //结构体初始化，若结构体没有完整赋值
//	                                                                //则最好执行此函数，给结构体所有成员都赋一个默认值
//	                                                                //避免结构体初值不确定的问题
//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;               //输出比较模式，选择PWM模式1
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;       //输出极性，选择为高，若选择极性为低，则输出高低电平取反
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   //输出使能
//	TIM_OCInitStructure.TIM_Pulse = 0;								//初始的CCR值
//	TIM_OC2Init(TIM2, &TIM_OCInitStructure);                        //将结构体变量交给TIM_OC2Init，配置TIM2的输出比较通道2
//	TIM_OC1Init(TIM2, &TIM_OCInitStructure);
//	/*TIM使能*/
//	TIM_Cmd(TIM2, ENABLE);			//使能TIM2，定时器开始运行
//}

///**
//  * 函    数：PWM设置CCR
//  * 参    数：Compare 要写入的CCR的值，范围：0~100
//  * 返 回 值：无
//  * 注意事项：CCR和ARR共同决定占空比，此函数仅设置CCR的值，并不直接是占空比
//  *           占空比Duty = CCR / (ARR + 1)
//  */
////void PWM_SetCompare2(uint16_t Compare)
////{
////	TIM_SetCompare2(TIM2, Compare);		//设置CCR2的值
////}
