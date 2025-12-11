#include "bsp_delay.h"

// SysTick 时钟因子
static uint32_t fac_us = 0;
static uint32_t fac_ms = 0;

/**
 * @brief  初始化延时函数
 * @note   基于SysTick轮询方式，不使用中断
 */
void Delay_Init(void)
{
    SysTick->CTRL &= ~SysTick_CTRL_CLKSOURCE_Msk;  // 选择外部时钟 HCLK/8
    fac_us = SystemCoreClock / 8000000;  // 168MHz/8 = 21
    fac_ms = fac_us * 1000;
}

/**
 * @brief  微秒延时
 * @param  us: 延时微秒数 (最大 798915us @168MHz)
 */
void Delayus(uint32_t us)
{
    uint32_t temp;
    SysTick->LOAD = us * fac_us;
    SysTick->VAL = 0x00;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
    do {
        temp = SysTick->CTRL;
    } while ((temp & SysTick_CTRL_ENABLE_Msk) && !(temp & SysTick_CTRL_COUNTFLAG_Msk));
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SysTick->VAL = 0x00;
}

/**
 * @brief  毫秒延时 (内部使用)
 * @param  ms: 延时毫秒数 (最大 798ms @168MHz)
 */
static void Delay_xms(uint16_t ms)
{
    uint32_t temp;
    SysTick->LOAD = ms * fac_ms;
    SysTick->VAL = 0x00;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
    do {
        temp = SysTick->CTRL;
    } while ((temp & SysTick_CTRL_ENABLE_Msk) && !(temp & SysTick_CTRL_COUNTFLAG_Msk));
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
    SysTick->VAL = 0x00;
}

/**
 * @brief  毫秒延时
 * @param  ms: 延时毫秒数 (0~65535)
 */
void Delayms(uint32_t ms)
{
    uint16_t repeat = ms / 500;
    uint16_t remain = ms % 500;
    while (repeat) {
        Delay_xms(500);
        repeat--;
    }
    if (remain) {
        Delay_xms(remain);
    }
}
