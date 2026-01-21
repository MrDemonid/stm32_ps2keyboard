#include "freq.h"

#include "stm32f103xb.h"


void SetSysClockTo72(void)
{
    // Сброс конфигурации RCC
    RCC->CR |= RCC_CR_HSION;          // включить HSI на всякий случай
    RCC->CFGR = 0;
    RCC->CR &= ~(RCC_CR_HSEON | RCC_CR_CSSON | RCC_CR_PLLON);
    RCC->CR &= ~(RCC_CR_HSEBYP);
    RCC->CIR = 0;

    // Включаем HSE
    RCC->CR |= RCC_CR_HSEON;

    // Ждем готовности HSE */
    while (!(RCC->CR & RCC_CR_HSERDY)) {}

    // Flash settings
    FLASH->ACR = FLASH_ACR_PRFTBE | FLASH_ACR_LATENCY_2;

    // HCLK = SYSCLK
    RCC->CFGR |= RCC_CFGR_HPRE_DIV1;

    // PCLK2 = HCLK
    RCC->CFGR |= RCC_CFGR_PPRE2_DIV1;

    // PCLK1 = HCLK / 2
    RCC->CFGR |= RCC_CFGR_PPRE1_DIV2;

    // Конфигурация PLL: PLLCLK = HSE * 9
    RCC->CFGR |= RCC_CFGR_PLLSRC | RCC_CFGR_PLLMULL9;

    // Включаем PLL */
    RCC->CR |= RCC_CR_PLLON;

    // Ждем готовности PLL
    while (!(RCC->CR & RCC_CR_PLLRDY)) {}

    // Назначаем PLL источником системных тиков */
    RCC->CFGR &= ~RCC_CFGR_SW;
    RCC->CFGR |= RCC_CFGR_SW_PLL;

    // Ждем пока сработает
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {}
}
