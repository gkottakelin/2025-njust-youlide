#include "dis_filter.h"
#include "usart.h"
#include "string.h"

#define DIST_THRESHOLD 700
#define DIST_HISTORY_SIZE 10

#define LEN 16
uint8_t ishead_f = 0,isdata_f = 0;
uint8_t rx_buffer[LEN];
uint16_t sta = 0;

uint8_t data=0;
int Distance_mm;
uint16_t Distance[DIST_HISTORY_SIZE];
uint16_t Distance_final = 0;

float yaw_angle = 0;
void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        data = USART_ReceiveData(USART1); 
        if(ishead_f == 1)
				{
					sta++;
					rx_buffer[sta] =  data;//(uint16_t)READ_REG(huart1.Instance->DR); 
					if(rx_buffer[sta] ==0xbb)
					{
						isdata_f = 1;
					}
				}
				else
				{
					sta=0;
					rx_buffer[sta] =  data;//(uint16_t)READ_REG(huart1.Instance->DR); 
					ishead_f=(rx_buffer[sta]==0xaa?1:0);
				}

				if(isdata_f == 1 && (sta==LEN-1))
				{
					//add data decode here.
					if (rx_buffer[0] == 0xAA && rx_buffer[15] == 0xBB)
					{
							//AX1
							yaw_angle = *((float*)&rx_buffer[1]);

							//Distance_mm
							Distance_mm = ((int)rx_buffer[5] << 8) | rx_buffer[6];
						
						  //Distance[1]~[9] <- Distance[2]~[10]
							for (int i = 0; i < DIST_HISTORY_SIZE; i++)
							{
									Distance[i] = Distance[i + 1];
							}
							Distance[DIST_HISTORY_SIZE - 1] = Distance_mm;
						Distance_final = (Distance[7] + Distance[8] + Distance[9]) / 3;
							memset(rx_buffer,0,16);
					}
						sta=0;
						ishead_f=0;
				}
//			USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}

void distance_filter(void)
{
    int distance_adjust = 0;

    for (int i = 1; i < DIST_HISTORY_SIZE; i++)
    {
        int diff = Distance[i] - Distance[i - 1];
        if (diff >= DIST_THRESHOLD || diff <= -DIST_THRESHOLD)
        {
            distance_adjust++;
        }
    }

    if (distance_adjust >= 2)
    {
        for (int i = 0; i < DIST_HISTORY_SIZE; i++)
        {
            Distance[i] = 2000;
        }
        Distance_final = 2000;
    }
    else
    {
        Distance_final = (Distance[7] + Distance[8] + Distance[9]) / 3;
    }
}

const uint16_t* get_filter_dis(void)
{
	return &Distance_final;
}

