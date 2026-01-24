#pragma once

#include <stdint.h>

#include "stm32f1xx.h"

#define GPIO_IS_INPUT(m)        (((m) & 0x3) == 0)
#define BIT(pin)                (1U << (pin))
#define GPIO_RESET(port, pin)   ((port)->BSRR = (1U << ((pin) + 16)))
#define GPIO_SET(port, pin)     ((port)->BSRR = (1U << (pin)))
#define GPIO_SWITCH(port, pin)  ((port)->ODR ^= (1U << (pin)));

#define GPIO_MODE_INVALID 0xC

/*
 * Режимы работы пина.
 */
typedef enum {
    /* Input */
    GPIO_IN_ANALOG      = 0x0,  // CNF=00 MODE=00
    GPIO_IN_FLOATING    = 0x4,  // CNF=01 MODE=00
    GPIO_IN_PUPD        = 0x8,  // CNF=10 MODE=00

    /* Output */
    GPIO_OUT_PP_10MHz   = 0x1,  // CNF=00 MODE=01
    GPIO_OUT_PP_2MHz    = 0x2,  // CNF=00 MODE=10
    GPIO_OUT_PP_50MHz   = 0x3,  // CNF=00 MODE=11

    GPIO_OUT_OD_10MHz   = 0x5,  // CNF=01 MODE=01
    GPIO_OUT_OD_2MHz    = 0x6,
    GPIO_OUT_OD_50MHz   = 0x7,

    /* Alternate function */
    GPIO_AF_PP_10MHz    = 0x9,  // CNF=10 MODE=01
    GPIO_AF_PP_2MHz     = 0xA,
    GPIO_AF_PP_50MHz    = 0xB,

    GPIO_AF_OD_10MHz    = 0xD,  // CNF=11 MODE=01
    GPIO_AF_OD_2MHz     = 0xE,
    GPIO_AF_OD_50MHz    = 0xF
} gpio_mode_t;

/*
 * Тип подтяжки.
 */
typedef enum {
    GPIO_PULL_NONE = -1,
    GPIO_PULL_DOWN = 0,
    GPIO_PULL_UP   = 1
} gpio_pull_t;


/**
 * Настройка режима работы пина.
 * @param port Порт (GPIOx)
 * @param pin Номер пина на порту.
 * @param mode Режим работы.
 */
static inline void gpio_config(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode)
{
    volatile uint32_t *cr;

    if (mode != GPIO_MODE_INVALID) {        // этот режим в даташите зарезервирован.
        if (pin < 8) {
            cr = &port->CRL;
        } else {
            pin -= 8;
            cr = &port->CRH;
        }

        const uint32_t shift = pin * 4;
        *cr &= ~(0x0FU << shift);
        *cr |=  ((uint32_t) mode << shift);
    }
}

/**
 * Управление подтяжкой пина.
 * @param port Порт (GPIOx)
 * @param pin Номер пина на порту.
 * @param pull Тип подтяжки.
 */
static inline void gpio_set_pull(GPIO_TypeDef *port, uint8_t pin, gpio_pull_t pull)
{
    if (pull == GPIO_PULL_UP)
        port->ODR |=  (1U << pin);
    else if (pull == GPIO_PULL_DOWN)
        port->ODR &= ~(1U << pin);
}

/**
 * Настройка режима работы пина и его подтяжки.
 * @param port Порт (GPIOx)
 * @param pin Номер пина на порту.
 * @param mode Режим работы.
 * @param pull Тип подтяжки.
 */
static inline void gpio_init(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode, gpio_pull_t pull)
{
    gpio_config(port, pin, mode);

    if (pull != GPIO_PULL_NONE)
        gpio_set_pull(port, pin, pull);
}
