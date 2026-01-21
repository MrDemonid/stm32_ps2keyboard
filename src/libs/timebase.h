#pragma once

#include <stdint.h>

#define TIMEBASE_MAX_DELAY_MS   59000   // макс значение для delay_ms() при частоте 72 Мгц


/**
 * Инициализация таймера времени SysTick.
 */
void timebase_init(void);

/**
 * Возвращает текущее время в msec.
 */
uint32_t time_ms(void);


/**
 * Инициализация DWT для точных задержек (delay_xx()).
 */
void dwt_init(void);

/**
 * Задержка в msec (не более 1000 msec).
 * Требует инициализации DWT.
 */
void delay_ms(uint32_t ms);

/**
 * Задержка в usec.
 * Требует инициализации DWT.
 */
void delay_us(uint32_t us);
