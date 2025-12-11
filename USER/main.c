#include "stm32f4xx.h"
#include "bsp_delay.h"
#include "led.h"
#include "motor.h"
#include "redray.h"

int main(void)
{
    uint8_t left, right;

    Delay_Init();
    LED_Init();
    Motor_Init();
    Redray_Init();

    while(1)
    {
        left = Redray_Left_Read();
        right = Redray_Right_Read();

        if (left == 0 && right == 0) {
            Car_Backward(1);
            Delayms(10);
            Car_Turn_Right(1);
            Delayms(30);
        } else if (left == 0&& right == 1) {
            Car_Turn_Right(1);
        } else if (right == 0&& left == 1) {
            Car_Turn_Left(1);
        } else {
            Car_Forward(1);
        }

        Delayms(30);
    }
}
