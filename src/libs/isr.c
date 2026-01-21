#include "isr.h"
#include "ps2.h"


void isr_exti_attach(GPIO_TypeDef *port, uint8_t pin, bool rising, bool falling, uint8_t irq_priority)
{
    // AFIO: выбрать порт для EXTI
    pin &= 0x0F;
    uint8_t exti_index = pin / 4;       // 0..3
    uint8_t exti_pos   = (pin % 4) * 4;
    AFIO->EXTICR[exti_index] &= ~(0xF << exti_pos);

    uint32_t port_code = 0;
    if      (port == GPIOA) port_code = 0;
    else if (port == GPIOB) port_code = 1;
    else if (port == GPIOC) port_code = 2;
    else if (port == GPIOD) port_code = 3;
    else if (port == GPIOE) port_code = 4;
    AFIO->EXTICR[exti_index] |= (port_code << exti_pos);

    // Настройка EXTI
    EXTI->IMR  |=  (1U << pin);         // разрешить прерывание
    EXTI->EMR  &= ~(1U << pin);         // event не нужен

    if (rising)
        EXTI->RTSR |=  (1U << pin);
    else
        EXTI->RTSR &= ~(1U << pin);

    if (falling)
        EXTI->FTSR |=  (1U << pin);
    else
        EXTI->FTSR &= ~(1U << pin);

    EXTI->PR = (1U << pin);               // сброс возможного pending

    // Настройка NVIC
    // Определяем IRQ канал по пину
    IRQn_Type irq = (pin <= 4) ? (IRQn_Type)(EXTI0_IRQn + pin) : (pin <= 9) ? EXTI9_5_IRQn : EXTI15_10_IRQn;
    NVIC_SetPriority(irq, irq_priority & 0x0F);
    NVIC_EnableIRQ(irq);
}


void isr_exti_detach(uint8_t pin)
{
    pin &= 0x0F;
    // Снимаем маску прерывания
    EXTI->IMR  &= ~(1 << pin);
    EXTI->EMR  &= ~(1 << pin);
    EXTI->RTSR &= ~(1 << pin);
    EXTI->FTSR &= ~(1 << pin);
    EXTI->PR = (1 << pin);              // сброс pending

    // Уточняем какой именно EXTI и строим маску оставшихся прерываний
    IRQn_Type irq;
    uint32_t mask = 0;
    if (pin <= 4) {
        irq = (IRQn_Type)(EXTI0_IRQn + pin);
        mask = EXTI->IMR & 0x1F;       // EXTI0..4

    } else if (pin <= 9) {
        irq = EXTI9_5_IRQn;
        mask = EXTI->IMR & 0x3E0;      // EXTI5..9

    } else {
        irq = EXTI15_10_IRQn;
        mask = EXTI->IMR & 0xFC00;     // EXTI10..15
    }

    // Если больше нет пинов в диапазоне IRQ, можно отключить NVIC
    if (!mask)
        NVIC_DisableIRQ(irq);
}

/*
  Единый обработчик для перрываний EXTI5-EXTI9
*/
void EXTI15_10_IRQHandler(void)
{
    if (EXTI->PR & PS2_IRQ)
    {
        ps2_clock_update(
            (CLOCK_PIN_PORT->IDR & CLOCK_PIN) != 0,
            (DATA_PIN_PORT->IDR  & DATA_PIN)  != 0
        );
        // Сброс флага EXTI
        EXTI->PR = PS2_IRQ;
    }
}

