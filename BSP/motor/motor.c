#include "motor.h"
#include "bsp_delay.h"

// 电机速度变量 (-100~100)
static int8_t g_LeftSpeed = 0;
static int8_t g_RightSpeed = 0;

// PWM计数器
static uint8_t g_PwmCounter = 0;

/**
 * @brief  初始化电机GPIO
 * @note   PA4/PD7控制左电机, PB7/PD6控制右电机
 */
void Motor_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOA, GPIOB, GPIOD时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB |
                           RCC_AHB1Periph_GPIOD, ENABLE);

    // 配置GPIO通用参数
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;

    // 配置左电机IN1
    GPIO_InitStructure.GPIO_Pin = MOTOR_L_IN1_PIN;
    GPIO_Init(MOTOR_L_IN1_PORT, &GPIO_InitStructure);

    // 配置左电机IN2
    GPIO_InitStructure.GPIO_Pin = MOTOR_L_IN2_PIN;
    GPIO_Init(MOTOR_L_IN2_PORT, &GPIO_InitStructure);

    // 配置右电机IN1
    GPIO_InitStructure.GPIO_Pin = MOTOR_R_IN1_PIN;
    GPIO_Init(MOTOR_R_IN1_PORT, &GPIO_InitStructure);

    // 配置右电机IN2
    GPIO_InitStructure.GPIO_Pin = MOTOR_R_IN2_PIN;
    GPIO_Init(MOTOR_R_IN2_PORT, &GPIO_InitStructure);

    // 初始状态：停止
    Car_Stop();
}

/**
 * @brief  设置左电机速度
 * @param  speed: -100~100, 正数前进, 负数后退, 0停止
 */
void Motor_Left_SetSpeed(int8_t speed)
{
    if (speed > 100) speed = 100;
    if (speed < -100) speed = -100;
    g_LeftSpeed = speed;
}

/**
 * @brief  设置右电机速度
 * @param  speed: -100~100, 正数前进, 负数后退, 0停止
 */
void Motor_Right_SetSpeed(int8_t speed)
{
    if (speed > 100) speed = 100;
    if (speed < -100) speed = -100;
    g_RightSpeed = speed;
}

/**
 * @brief  软件PWM驱动一个周期
 * @note   需要在主循环中持续调用
 */
void Motor_PWM_Run(void)
{
    uint8_t leftDuty, rightDuty;

    // 计算占空比(取绝对值)
    leftDuty = (g_LeftSpeed >= 0) ? g_LeftSpeed : -g_LeftSpeed;
    rightDuty = (g_RightSpeed >= 0) ? g_RightSpeed : -g_RightSpeed;

    // 左电机PWM控制 (L9110: 正转IN1=PWM/IN2=0, 反转IN1=0/IN2=PWM)
    if (g_LeftSpeed > 0) {
        // 正转: IN1输出PWM, IN2保持低
        MOTOR_L_IN2_LOW();
        if (g_PwmCounter < leftDuty) {
            MOTOR_L_IN1_HIGH();
        } else {
            MOTOR_L_IN1_LOW();
        }
    } else if (g_LeftSpeed < 0) {
        // 反转: IN1保持低, IN2输出PWM
        MOTOR_L_IN1_LOW();
        if (g_PwmCounter < leftDuty) {
            MOTOR_L_IN2_HIGH();
        } else {
            MOTOR_L_IN2_LOW();
        }
    } else {
        // 停止: 两个都低
        MOTOR_L_IN1_LOW();
        MOTOR_L_IN2_LOW();
    }

    // 右电机PWM控制 (L9110: 正转IN1=PWM/IN2=0, 反转IN1=0/IN2=PWM)
    if (g_RightSpeed > 0) {
        // 正转: IN1输出PWM, IN2保持低
        MOTOR_R_IN2_LOW();
        if (g_PwmCounter < rightDuty) {
            MOTOR_R_IN1_HIGH();
        } else {
            MOTOR_R_IN1_LOW();
        }
    } else if (g_RightSpeed < 0) {
        // 反转: IN1保持低, IN2输出PWM
        MOTOR_R_IN1_LOW();
        if (g_PwmCounter < rightDuty) {
            MOTOR_R_IN2_HIGH();
        } else {
            MOTOR_R_IN2_LOW();
        }
    } else {
        // 停止: 两个都低
        MOTOR_R_IN1_LOW();
        MOTOR_R_IN2_LOW();
    }

    // 延时并更新计数器
    Delayus(10);  // 10us延时，PWM频率约1000Hz
    g_PwmCounter++;
    if (g_PwmCounter >= PWM_PERIOD) {
        g_PwmCounter = 0;
    }
}

/**
 * @brief  小车前进
 * @param  speed: 速度0-100
 */
void Car_Forward(uint8_t speed)
{
    Motor_Left_SetSpeed(speed);
    Motor_Right_SetSpeed(speed);
}

/**
 * @brief  小车后退
 * @param  speed: 速度0-100
 */
void Car_Backward(uint8_t speed)
{
    Motor_Left_SetSpeed(-(int8_t)speed);
    Motor_Right_SetSpeed(-(int8_t)speed);
}

/**
 * @brief  小车左转
 * @param  speed: 速度0-100
 */
void Car_Turn_Left(uint8_t speed)
{
    Motor_Left_SetSpeed(-(int8_t)speed);
    Motor_Right_SetSpeed((int8_t)speed);
}

/**
 * @brief  小车右转
 * @param  speed: 速度0-100
 */
void Car_Turn_Right(uint8_t speed)
{
    Motor_Left_SetSpeed((int8_t)speed);
    Motor_Right_SetSpeed(-(int8_t)speed);
}

/**
 * @brief  小车停止
 */
void Car_Stop(void)
{
    Motor_Left_SetSpeed(0);
    Motor_Right_SetSpeed(0);
}
