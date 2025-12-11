#include "redray.h"

// 左: PA8, 右: PG9

void Redray_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOG, ENABLE);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_Init(GPIOG, &GPIO_InitStructure);
}

uint8_t Redray_Left_Read(void)
{
    return GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_8);
}

uint8_t Redray_Right_Read(void)
{
    return GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_9);
}
