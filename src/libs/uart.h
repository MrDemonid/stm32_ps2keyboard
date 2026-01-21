//
// Created by Andrey on 17.01.2026.
//
#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "stm32f1xx.h" // CMSIS для STM32F1

#define UART_BAUD       57600
#define USE_UART_PORT   1
// #define _UART_INTERRUPT
#define RX_BUF_SIZE     64              // размер буфера для приема символов

//#define _UART_INTERRUPT                 // прерывания присутствуют
#define _UART_PRIORITY          0       // приоритет IRQ
#define _UART_SUBPRIORITY       0       // субприоритет


#if USE_UART_PORT == 1
    #define UART_PORT         USART1
    #define UART_TX_PIN       9        // PA9  (USART1_TX)
    #define UART_RX_PIN       10       // PA10 (USART1_RX)
    #define UART_GPIO_PORT_TX GPIOA
    #define UART_GPIO_PORT_RX GPIOA
    #define UART_IRQ          USART1_IRQn
#elif USE_UART_PORT == 2
    #define UART_PORT         USART2
    #define UART_TX_PIN       2        // PA2 (USART2_TX)
    #define UART_RX_PIN       3        // PA3 (USART2_RX)
    #define UART_GPIO_PORT_TX GPIOA
    #define UART_GPIO_PORT_RX GPIOA
    #define UART_IRQ          USART2_IRQn
#elif USE_UART_PORT == 3
    #define UART_PORT         USART3
    #define UART_TX_PIN       10       // PB10 (USART3_TX)
    #define UART_RX_PIN       11       // PB11 (USART3_RX)
    #define UART_GPIO_PORT_TX GPIOB
    #define UART_GPIO_PORT_RX GPIOB
    #define UART_IRQ          USART3_IRQn
#elif USE_UART_PORT == 4
    #define UART_PORT         UART4
    #define UART_TX_PIN       10       // PC10 (UART4_TX)
    #define UART_RX_PIN       11       // PC11 (UART4_RX)
    #define UART_GPIO_PORT_TX GPIOC
    #define UART_GPIO_PORT_RX GPIOC
    #define UART_IRQ          UART4_IRQn
#elif USE_UART_PORT == 5
    #define UART_PORT         UART5
    #define UART_TX_PIN       12       // PC12 (UART5_TX)
    #define UART_RX_PIN       2        // PD2  (UART5_RX)
    #define UART_GPIO_PORT_TX GPIOC
    #define UART_GPIO_PORT_RX GPIOD
    #define UART_IRQ          UART5_IRQn
#endif


void uart_init(void);

/**
 * Отправка ascii-строки на устройство.
 * @param buf Буфер.
 * @param len Размер в символах.
 * @return Кол-во отправленных байт.
 */
size_t uart_write(const char *buf, size_t len);

/**
 * Прием ascii-строки с устройства (блокирующая версия, чтобы не ломать scanf и Ko).
 * Прием заканчивается по символу переноса строки ('\r' или '\n') или по достижении конца буфера.
 * @param buf Буфкр.
 * @param len Размер буфера в символах.
 * @return >0 - кол-во прочитанных байт; <0 - ошибка.
 */
size_t uart_read(char *buf, size_t len);

/**
 * Отправка символа на UART
 */
void uart_writeChar(char ch);

/**
 * Прием символа (прямое блокирующее чтение из порта).
 * Блокирующая операция.
 * @return
 */
int uart_readChar(void);
