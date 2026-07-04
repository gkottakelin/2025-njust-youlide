#include "stm32f10x.h"
#include <stdio.h>

void USART2_Init(void)
{
    // 1. 开启时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);           // GPIOA 用于 PA2, PA3
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);          // USART2 属于 APB1

    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 2. 配置 PA2 为 TX
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置 PA3 为 RX
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 3. USART2 参数配置
    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART2, &USART_InitStructure);

    // 4. 开启 USART2 中断接收
    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

    // 5. 配置中断优先级
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 6. 启动串口
    USART_Cmd(USART2, ENABLE);
}


void ble_send(uint8_t* data,uint16_t len)
{
	for(int t=0;t<len;t++)
	{
		USART_SendData(USART2, data[t]);//?¨°¡ä??¨²1¡¤¡é?¨ª¨ºy?Y
		while(USART_GetFlagStatus(USART2,USART_FLAG_TC)!=SET);//¦Ì¨¨¡äy¡¤¡é?¨ª?¨¢¨º?
	}
}
#include <string.h>  // 提供 strlen()



void send_string_to_ble(const char* str)
{
    ble_send((uint8_t*)str, strlen(str));  // 转为 uint8_t* 并发送
}



int fputc(int ch, FILE *f)
{
    USART_SendData(USART2, (uint8_t)ch);
    while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
    return ch;
}




#define RX_BUF_SIZE 100
volatile uint8_t rx2_buffer[RX_BUF_SIZE]; // 接收缓冲区
volatile uint8_t rx2_index = 0;           // 当前接收索引
volatile uint8_t rx2_ready = 0;           // 一帧接收完成标志

void USART2_IRQHandler(void)
{
    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
    {
//        uint8_t data = USART_ReceiveData(USART2) & 0xFF;

//        if (!rx2_ready)  // 只有在上一帧处理完后才接收
//        {
//            if (rx2_index < RX_BUF_SIZE - 1)
//            {
//                rx2_buffer[rx2_index++] = data;

//                // 检测 "\r\n" 结束符
//                if (rx2_index >= 2 &&
//                    rx2_buffer[rx2_index - 2] == '\r' &&
//                    rx2_buffer[rx2_index - 1] == '\n')
//                {
//                    rx2_buffer[rx2_index] = '\0'; // 字符串结尾
//                    rx2_ready = 1;
//                    rx2_index = 0; // 可选，立即准备下一次接收
//                }
//            }
//            else
//            {
//                rx2_index = 0; // 越界保护
//            }
//        }

        USART_ClearITPendingBit(USART2, USART_IT_RXNE);
    }
}
