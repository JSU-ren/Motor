#ifndef __KEY_H
#define __KEY_H

#include "stm32f4xx.h"

// KEY0 - PA0
#define KEY0_GPIO_PORT      GPIOA
#define KEY0_GPIO_PIN       GPIO_Pin_0
#define KEY0_GPIO_CLK       RCC_AHB1Periph_GPIOA

// KEY1 - PE2 (默认高电平)
#define KEY1_GPIO_PORT      GPIOE
#define KEY1_GPIO_PIN       GPIO_Pin_2
#define KEY1_GPIO_CLK       RCC_AHB1Periph_GPIOE

// KEY2 - PE3 (默认高电平)
#define KEY2_GPIO_PORT      GPIOE
#define KEY2_GPIO_PIN       GPIO_Pin_3
#define KEY2_GPIO_CLK       RCC_AHB1Periph_GPIOE

// KEY3 - PE4 (默认高电平)
#define KEY3_GPIO_PORT      GPIOE
#define KEY3_GPIO_PIN       GPIO_Pin_4
#define KEY3_GPIO_CLK       RCC_AHB1Periph_GPIOE

void KEY_Init(void);

#endif
