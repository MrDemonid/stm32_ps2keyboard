#include "stm32f1xx.h"
#include "timebase.h"

static volatile uint32_t ticks_ms;

#ifndef INC_FREERTOS_H
void SysTick_Handler(void)
{
    ticks_ms++;
}

void sysTick_init(void)
{
    ticks_ms = 0;
    SysTick->LOAD = (SystemCoreClock / 1000UL) - 1;
    SysTick->VAL  = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}

uint32_t tick_ms(void)
{
    return ticks_ms;
}
#endif


void timebase_init(void)
{
    SystemCoreClockUpdate();
#ifndef INC_FREERTOS_H
    sysTick_init();
#endif
    if (!(CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk))
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void delay_ms(uint32_t ms)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t cycles = (SystemCoreClock / 1000UL) * (ms < TIMEBASE_MAX_DELAY_MS ? ms: TIMEBASE_MAX_DELAY_MS);
    while ((DWT->CYCCNT - start) < cycles);
}

void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t cycles = (SystemCoreClock / 1000000UL) * us;
    while ((DWT->CYCCNT - start) < cycles);
}
