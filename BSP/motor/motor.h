#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f4xx.h"

// 电机控制引脚 - TIM3 (PC6/PC7/PC8/PC9)
// 左电机: PC6(TIM3_CH1) - IN1, PC7(TIM3_CH2) - IN2
// 右电机: PC8(TIM3_CH3) - IN1, PC9(TIM3_CH4) - IN2

// PWM参数
#define MOTOR_PWM_PERIOD    1000    // PWM周期，频率 = 84MHz / 84 / 1000 = 1kHz

/**
 * @brief  初始化电机(TIM3 PWM)
 */
void Motor_Init(void);

/**
 * @brief  设置左电机速度
 * @param  speed: -100~100, 正数前进, 负数后退, 0停止
 */
void Motor_Left_SetSpeed(int8_t speed);

/**
 * @brief  设置右电机速度
 * @param  speed: -100~100, 正数前进, 负数后退, 0停止
 */
void Motor_Right_SetSpeed(int8_t speed);

/**
 * @brief  小车前进
 * @param  speed: 速度0-100
 */
void Car_Forward(uint8_t speed);

/**
 * @brief  小车后退
 * @param  speed: 速度0-100
 */
void Car_Backward(uint8_t speed);

/**
 * @brief  小车左转
 * @param  speed: 速度0-100
 */
void Car_Turn_Left(uint8_t speed);

/**
 * @brief  小车右转
 * @param  speed: 速度0-100
 */
void Car_Turn_Right(uint8_t speed);

/**
 * @brief  小车停止
 */
void Car_Stop(void);

#endif /* __MOTOR_H */
