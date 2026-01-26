#pragma once

#include <stdint.h>

#ifdef __has_include
#  if __has_include("FreeRTOS.h")
    #include "FreeRTOS.h"
    #include "task.h"
#  endif
#endif


#define TIMEBASE_MAX_DELAY_MS   59000   // макс значение для delay_ms() при частоте 72 Мгц


/**
 * Возвращает текущее время в msec.
 */
#ifndef INC_FREERTOS_H
    uint32_t tick_ms(void);
#endif


/**
 * Инициализация DWT для точных задержек (delay_xx()).
 */
void timebase_init(void);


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


/**
 * Безопасная версия задержки.
 */
static inline void bsp_delay_ms(uint32_t ms) {
#ifdef INC_FREERTOS_H
    if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING)
    {
        vTaskDelay(pdMS_TO_TICKS(ms));
    }
    else
    {
        delay_ms(ms);   // busy wait (SysTick / DWT)
    }
#else
    delay_ms(ms);
#endif
}

