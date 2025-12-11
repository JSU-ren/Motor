#ifndef __LED_H
#define __LED_H

#include "stm32f4xx.h"

// LED0 - PF9
#define LED0_PIN        GPIO_Pin_9
#define LED0_PORT       GPIOF

// LED1 - PF10
#define LED1_PIN        GPIO_Pin_10
#define LED1_PORT       GPIOF

// LED2 - PE13
#define LED2_PIN        GPIO_Pin_13
#define LED2_PORT       GPIOE

// LED3 - PE14
#define LED3_PIN        GPIO_Pin_14
#define LED3_PORT       GPIOE

// LED控制宏 (低电平点亮)
#define LED0_ON()       GPIO_ResetBits(LED0_PORT, LED0_PIN)
#define LED0_OFF()      GPIO_SetBits(LED0_PORT, LED0_PIN)

#define LED1_ON()       GPIO_ResetBits(LED1_PORT, LED1_PIN)
#define LED1_OFF()      GPIO_SetBits(LED1_PORT, LED1_PIN)

#define LED2_ON()       GPIO_ResetBits(LED2_PORT, LED2_PIN)
#define LED2_OFF()      GPIO_SetBits(LED2_PORT, LED2_PIN)

#define LED3_ON()       GPIO_ResetBits(LED3_PORT, LED3_PIN)
#define LED3_OFF()      GPIO_SetBits(LED3_PORT, LED3_PIN)

/**
 * @brief  初始化LED GPIO
 */
void LED_Init(void);

/**
 * @brief  LED翻转函数
 */
void LED0_TOGGLE(void);
void LED1_TOGGLE(void);
void LED2_TOGGLE(void);
void LED3_TOGGLE(void);

#endif /* __LED_H */
