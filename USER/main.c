#include "stm32f4xx.h"
#include "bsp_delay.h"
#include "led.h"
#include "motor.h"
//PA8 DCMI__XCLK
//PG9 DCMI_PWDN

int main(void)
{
    Delay_Init();         // 初始化延时
    LED_Init();           // 初始化LED
    Motor_Init();         // 初始化电机

    Car_Forward(100);     // 100%速度前进

    while(1)
    {
        Motor_PWM_Run();  // 软件PWM驱动，必须持续调用
    }
}
