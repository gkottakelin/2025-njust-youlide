#include "usart.h"
#include "stm32f10x.h"                  // Device header


void USART1_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1 | RCC_APB2Periph_AFIO, ENABLE);
    NVIC_InitTypeDef NVIC_InitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;

    // TX - PA9
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // RX - PA10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // ??????
    // GPIO_PinRemapConfig(GPIO_Remap_USART1, ENABLE);

    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_Init(USART1, &USART_InitStructure);

    // ????(???????)
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    USART_Cmd(USART1, ENABLE);
}





#define LEN 16
#define LEN2 16
uint8_t ishead_f = 0,isdata_f = 0;
uint8_t ishead_f2 = 0,isdata_f2 = 0;
uint8_t rx_buffer[LEN];
uint8_t rx_buffer2[LEN];
uint16_t sta = 0;
uint16_t sta2 = 0;
#include "string.h"

uint16_t distance;
uint8_t binary_led;
uint8_t final_cehui_adjust;

uint8_t speed1;
uint8_t d1;

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        uint8_t data = USART_ReceiveData(USART1); 

				if(ishead_f == 1)
				{
					sta++;
					rx_buffer[sta] =  data;//(uint16_t)READ_REG(huart1.Instance->DR); 
					if(rx_buffer[sta] ==0xbb)
					{
						isdata_f = 1;
					}
//					if(sta>=LEN-1)
//						sta=0;
				}
				else
				{
					sta=0;
					rx_buffer[sta] =  data;//(uint16_t)READ_REG(huart1.Instance->DR); 
					ishead_f=(rx_buffer[sta]==0xaa?1:0);
				}

				if(isdata_f == 1 && (sta==LEN-1))
				{
					if (rx_buffer[0] == 0xAA && rx_buffer[15] == 0xBB)
					//add data decode here.
//					  uint8_t d1 = rx_buffer[1];
//						uint8_t d2 = rx_buffer[2];
//						uint8_t d3 = rx_buffer[3];
//						uint8_t d4 = rx_buffer[4];
//						uint8_t d5 = rx_buffer[5];
						final_cehui_adjust = rx_buffer[1];
						speed1 = rx_buffer[2];
						d1 = rx_buffer[3];
					//distance = ((uint16_t)rx_buffer[1] << 8) | rx_buffer[2];
//					binary_led = (d1 << 4) | (d2 << 3) | (d3 << 2) | (d4 << 1) | (d5 << 0);
					
				sta=0;
//				isdata_f=0	;
				ishead_f=0;
				}
			
//				USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}





const uint8_t * get_lED(void)
{
	return &binary_led;
}



uint8_t get_final_adjust(void)
{
	return final_cehui_adjust;
}


uint8_t speed_get(void)
{
	return speed1;
}

uint8_t d_get(void)
{
	return d1;
}

void u1_send(uint8_t* data,uint16_t len)
{
	for(int t=0;t<len;t++)
	{
		USART_SendData(USART1, data[t]);//?¨°¡ä??¨²1¡¤¡é?¨ª¨ºy?Y
		while(USART_GetFlagStatus(USART1,USART_FLAG_TC)!=SET);//¦Ì¨¨¡äy¡¤¡é?¨ª?¨¢¨º?
	}
}


//#include "stm32f10x.h"
//#include <stdio.h>


//int fputc(int ch, FILE *f)
//{
//    USART_SendData(USART1, (uint8_t)ch);
//    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
//    return ch;
//}
