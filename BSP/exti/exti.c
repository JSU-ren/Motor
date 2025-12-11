#include "exti.h"
#include <stdio.h>
#include "led.h"
#include "bsp_delay.h"
void EXTI_KEY_Init(void)
{
    EXTI_InitTypeDef EXTI_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    // 使能 SYSCFG 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOA, EXTI_PinSource0);

    EXTI_InitStruct.EXTI_Line = EXTI_Line0;
    EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel = EXTI0_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // ==================== EXTI2 - PE2 (KEY1) ====================
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource2);

    EXTI_InitStruct.EXTI_Line = EXTI_Line2;
    EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel = EXTI2_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // ==================== EXTI3 - PE3 (KEY2) ====================
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource3);

    EXTI_InitStruct.EXTI_Line = EXTI_Line3;
    EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel = EXTI3_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    // ==================== EXTI4 - PE4 (KEY3) ====================
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource4);

    EXTI_InitStruct.EXTI_Line = EXTI_Line4;
    EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel = EXTI4_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 3;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
}

/**
 * @brief  EXTI0 中断服务函数 (PA0 - KEY0)
 */
void EXTI0_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line0) != RESET)
    {   
        if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0) // 按键按下（低电平）
        {
            Delayms(20); // 消抖延时
            if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0) // 再次确认
            {
                while(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0) == 0); // 等待释放
                LED0_TOGGLE(); // 切换LED0状态
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line0);
    }
}

/**
 * @brief  EXTI2 中断服务函数 (PE2 - KEY1)
 */
void EXTI2_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line2) != RESET)
    {
        if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_2) == 0)
        {
            Delayms(20);
            if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_2) == 0)
            {
                while(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_2) == 0);
                LED1_TOGGLE();
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line2);
    }
}

/**
 * @brief  EXTI3 中断服务函数 (PE3 - KEY2)
 */
void EXTI3_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line3) != RESET)
    {
        if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_3) == 0)
        {
            Delayms(20);
            if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_3) == 0)
            {
                while(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_3) == 0);
                LED2_TOGGLE();
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line3);
    }
}

/**
 * @brief  EXTI4 中断服务函数 (PE4 - KEY3)
 */
void EXTI4_IRQHandler(void)
{
    if (EXTI_GetITStatus(EXTI_Line4) != RESET)
    {
        if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_4) == 0)
        {
            Delayms(20);
            if(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_4) == 0)
            {
                while(GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_4) == 0);
                LED3_TOGGLE();
            }
        }
        EXTI_ClearITPendingBit(EXTI_Line4);
    }
}
