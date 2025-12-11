#include "led.h"

/**
 * @brief  初始化LED GPIO
 * @note   PF9/PF10/PE13/PE14 配置为推挽输出
 */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOF和GPIOE时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF | RCC_AHB1Periph_GPIOE, ENABLE);

    // 配置GPIOF的LED引脚 (PF9, PF10)
    GPIO_InitStructure.GPIO_Pin = LED0_PIN | LED1_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOF, &GPIO_InitStructure);

    // 配置GPIOE的LED引脚 (PE13, PE14)
    GPIO_InitStructure.GPIO_Pin = LED2_PIN | LED3_PIN;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    // 初始状态：全部熄灭
    GPIO_SetBits(GPIOF, LED0_PIN | LED1_PIN);
    GPIO_SetBits(GPIOE, LED2_PIN | LED3_PIN);
}

void LED0_TOGGLE(void)
{
    if(GPIO_ReadOutputDataBit(GPIOF, LED0_PIN))
        LED0_ON();
    else
        LED0_OFF();
}

void LED1_TOGGLE(void)
{
    if(GPIO_ReadOutputDataBit(GPIOF, LED1_PIN))
        LED1_ON();
    else
        LED1_OFF();
}

void LED2_TOGGLE(void)
{
    if(GPIO_ReadOutputDataBit(GPIOE, LED2_PIN))
        LED2_ON();
    else
        LED2_OFF();
}

void LED3_TOGGLE(void)
{
    if(GPIO_ReadOutputDataBit(GPIOE, LED3_PIN))
        LED3_ON();
    else
        LED3_OFF();
}
