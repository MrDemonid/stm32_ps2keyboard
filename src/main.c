#include <stdint.h>
#include <stdio.h>

#include "stm32f103xb.h"

#include "sys/freq.h"
#include "libs/gpio.h"
#include "libs//timebase.h"
#include "libs/uart.h"
#include "libs/ps2.h"
#include "libs/st7735/console.h"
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

/*
 * Инициализация используемого железа.
 */
void init_hardware(void) {
    SetSysClockTo72();
    // инициализируем счетчик таймера и DWT (для точных микросекундных задержек)
    timebase_init();
    timebase_init();
    // и инициализируем UART
    uart_init();
    // инициализируем дисплей
    lcd_Init();
    con_init();
    // отключаем буферизацию стандартного вывода, поскольку используем UART
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
    // переопределяем ввод/вывод
    io_set_device(DEV_COMBO);       // input - UART, output - ST7735
    printf("Start at %lu MHz\n", SystemCoreClock / 1000 / 1000);
    // подключаем клавиатуру
    ps2_init();
    // настраиваем светодиод и кнопку
    init_led();
    init_btn();
    delay_ms(100);
}


/*
 * Бесконечный цикл с миганием светодиода и выводом на экран нажатых клавишь клавиатуры.
 */
void loop_keyboard(void)
{
    uint16_t lastFlags = ps2_getflags();
    uint32_t lastTick = tick_ms();

    while (1)
    {
        if (tick_ms() - lastTick > 1000) {
            GPIO_SWITCH(LED_PORT, LED_PIN);
            lastTick = tick_ms();
        }
        if (btn_pressed()) {
            lcd_SetOrientation(lcd_GetOrientation() + 1);
            con_clear();
            printf("Orient: %d\n", lcd_GetOrientation() * 90);
            while (btn_pressed()) {}
            bsp_delay_ms(30);       // anti дребезг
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


void main(void)
{
    init_hardware();
    loop_keyboard();
}
