#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f4xx.h"

// 左电机控制引脚 - PA4, PD7 (交换IN1/IN2修正方向)
#define MOTOR_L_IN1_PIN     GPIO_Pin_7
#define MOTOR_L_IN1_PORT    GPIOD
#define MOTOR_L_IN2_PIN     GPIO_Pin_4
#define MOTOR_L_IN2_PORT    GPIOA

// 右电机控制引脚 - PB7, PD6 (交换IN1/IN2修正方向)
#define MOTOR_R_IN1_PIN     GPIO_Pin_6
#define MOTOR_R_IN1_PORT    GPIOD
#define MOTOR_R_IN2_PIN     GPIO_Pin_7
#define MOTOR_R_IN2_PORT    GPIOB

// 软件PWM参数
#define PWM_PERIOD          100     // PWM周期(us为单位的循环次数)

// 左电机控制宏
#define MOTOR_L_IN1_HIGH()  GPIO_SetBits(MOTOR_L_IN1_PORT, MOTOR_L_IN1_PIN)
#define MOTOR_L_IN1_LOW()   GPIO_ResetBits(MOTOR_L_IN1_PORT, MOTOR_L_IN1_PIN)
#define MOTOR_L_IN2_HIGH()  GPIO_SetBits(MOTOR_L_IN2_PORT, MOTOR_L_IN2_PIN)
#define MOTOR_L_IN2_LOW()   GPIO_ResetBits(MOTOR_L_IN2_PORT, MOTOR_L_IN2_PIN)

// 右电机控制宏
#define MOTOR_R_IN1_HIGH()  GPIO_SetBits(MOTOR_R_IN1_PORT, MOTOR_R_IN1_PIN)
#define MOTOR_R_IN1_LOW()   GPIO_ResetBits(MOTOR_R_IN1_PORT, MOTOR_R_IN1_PIN)
#define MOTOR_R_IN2_HIGH()  GPIO_SetBits(MOTOR_R_IN2_PORT, MOTOR_R_IN2_PIN)
#define MOTOR_R_IN2_LOW()   GPIO_ResetBits(MOTOR_R_IN2_PORT, MOTOR_R_IN2_PIN)

/**
 * @brief  初始化电机GPIO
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
 * @brief  软件PWM驱动一个周期
 * @note   需要在主循环中持续调用
 */
void Motor_PWM_Run(void);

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

