#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "stm32f1xx.h" // CMSIS для STM32F1


/**
 * Настройка EXTI для конкретного пина.
 * @param port: GPIOA..GPIOE
 * @param pin: Пин (0..15)
 * @param rising: разрешить срабатывание по фронту
 * @param falling: разрешить срабатывание по спаду
 * @param irq_priority: приоритет NVIC (0-15)
 */
void isr_exti_attach(GPIO_TypeDef *port, uint8_t pin, bool rising, bool falling, uint8_t irq_priority);

/**
 * Отключение EXTI для конкретного пина.
 * @param pin Пин (0..15)
 */
void isr_exti_detach(uint8_t pin);

