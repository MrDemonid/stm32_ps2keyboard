#include <stdint.h>
#include <stdio.h>

#include "stm32f103xb.h"

#include "libs/gpio.h"
#include "libs//timebase.h"
#include "libs/uart.h"
#include "libs/ps2.h"
#include "libs/st7735/console.h"
#include "libs/st7735/fonts.h"
#include "libs/st7735/st7735.h"
#include "sys/retarget.h"


#define LED_PORT        GPIOC
#define LED_PIN         13U
#define BTN_PORT        GPIOA
#define BTN_PIN         0U


void init_led(void) {
    // включаем тактирование портов
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;

    // настраиваем PC13 как выход push-pull
    gpio_config(LED_PORT, LED_PIN, GPIO_OUT_PP_2MHz);

    GPIO_RESET(LED_PORT, LED_PIN);        // зажигаем светодиод (PC13 = 0)
    // GPIOC->ODR &= ~GPIO_ODR_ODR13;
}

void init_btn(void) {
    // включаем тактирование портов
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

    // настраиваем PA0 как вход с подтяжкой к питанию
    gpio_init(BTN_PORT, BTN_PIN, GPIO_IN_PUPD, GPIO_PULL_UP);
}

bool btn_pressed(void) {
    return (GPIOA->IDR & GPIO_IDR_IDR0) == 0;
}

/**
 * Перевод тактирования (МК и периферии) на максимально возможную частоту.
 */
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


int main(void)
{
    SetSysClockTo72();

    // инициализируем счетчик таймера и DWT (для точных микросекундных задержек)
    SystemCoreClockUpdate();
    timebase_init();
    dwt_init();

    // и инициализируем UART
    uart_init();

    // инициализируем дисплей
    ST7735_Init();
    con_init();

    // отключаем буферизацию стандартного вывода, поскольку используем UART
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    // переопределяем ввод/вывод
    io_set_device(DEV_COMBO);       // input - UART, output - ST7735
    printf("Start at %lu Hz\n", SystemCoreClock);

    delay_ms(200);
    GPIO_SWITCH(LED_PORT, LED_PIN);

    // подключаем клавиатуру
    ps2_init();

    // настраиваем светодиод и кнопку
    init_led();
    init_btn();
    delay_ms(300);

    // входим в бесконечный цикл
    uint16_t lastFlags = ps2_getflags();
    uint32_t lastTick = time_ms();

    while (1)
    {
        if (time_ms() - lastTick > 1000) {
            GPIO_SWITCH(LED_PORT, LED_PIN);
            lastTick = time_ms();
        }
        uint16_t flags = ps2_getflags();
        if (lastFlags != flags) {
            if ((flags & (FL_SCROLLLOCK|FL_NUMLOCK|FL_CAPSLOCK)) != (lastFlags & (FL_SCROLLLOCK|FL_NUMLOCK|FL_CAPSLOCK)))
            {
                ps2_update_leds();
            }
            printf("\n[flags: %02X]\n", flags);
            lastFlags = flags;
        }
        if (ps2_kbhit()) {
            uint8_t ch = ps2_getc();
            uint8_t nd = ps2_getc();
            if (ch == 0) {
                printf("[%02X] ", nd);
            } else {
                switch (ch) {
                    case 0x0D: printf("\n"); break;
                    case 0x1B: printf("[ESC] "); break;
                    case 0x08: printf("[BS] "); break;
                    default:
                        printf("%c ", ch);
                }
            }
        }
    }
}
