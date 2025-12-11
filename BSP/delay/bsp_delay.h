#ifndef __BSP_DELAY_H
#define __BSP_DELAY_H

#include "stm32f4xx.h"

// 初始化延时函数
void Delay_Init(void);

// 毫秒延时
void Delayms(uint32_t ms);

// 微秒延时
void Delayus(uint32_t us);

#endif /* __BSP_DELAY_H */
