#ifndef __DIS_FILTER
#define __DIS_FILTER
#include "stm32f10x.h"
extern float yaw_angle;
const uint16_t* get_filter_dis(void);
void distance_filter(void);
#endif

