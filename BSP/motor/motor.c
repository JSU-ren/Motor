#include "motor.h"

// 左电机: PB6/PB7, 右电机: PC8/PC9

void Motor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_GPIOC, ENABLE);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8 | GPIO_Pin_9;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    Car_Stop();
}

void Motor_Left_SetSpeed(int8_t speed)
{
    if (speed > 0) {
        GPIO_SetBits(GPIOB, GPIO_Pin_6);
        GPIO_ResetBits(GPIOB, GPIO_Pin_7);
    } else if (speed < 0) {
        GPIO_ResetBits(GPIOB, GPIO_Pin_6);
        GPIO_SetBits(GPIOB, GPIO_Pin_7);
    } else {
        GPIO_ResetBits(GPIOB, GPIO_Pin_6);
        GPIO_ResetBits(GPIOB, GPIO_Pin_7);
    }
}

void Motor_Right_SetSpeed(int8_t speed)
{
    if (speed > 0) {
        GPIO_SetBits(GPIOC, GPIO_Pin_8);
        GPIO_ResetBits(GPIOC, GPIO_Pin_9);
    } else if (speed < 0) {
        GPIO_ResetBits(GPIOC, GPIO_Pin_8);
        GPIO_SetBits(GPIOC, GPIO_Pin_9);
    } else {
        GPIO_ResetBits(GPIOC, GPIO_Pin_8);
        GPIO_ResetBits(GPIOC, GPIO_Pin_9);
    }
}

void Car_Forward(uint8_t speed)
{
    Motor_Left_SetSpeed(speed > 0 ? 1 : 0);
    Motor_Right_SetSpeed(speed > 0 ? 1 : 0);
}

void Car_Backward(uint8_t speed)
{
    Motor_Left_SetSpeed(speed > 0 ? -1 : 0);
    Motor_Right_SetSpeed(speed > 0 ? -1 : 0);
}

void Car_Turn_Left(uint8_t speed)
{
    Motor_Left_SetSpeed(0);
    Motor_Right_SetSpeed(speed > 0 ? 1 : 0);
}

void Car_Turn_Right(uint8_t speed)
{
    Motor_Left_SetSpeed(speed > 0 ? 1 : 0);
    Motor_Right_SetSpeed(0);
}

void Car_Stop(void)
{
    Motor_Left_SetSpeed(0);
    Motor_Right_SetSpeed(0);
}
