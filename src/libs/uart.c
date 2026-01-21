#include <stddef.h>
#include "uart.h"
#include "gpio.h"


#ifdef _UART_INTERRUPT
    // Ring buffer для приема данных
    #define RX_BUF_SIZE_USER RX_BUF_SIZE
    volatile char rxBuffer[RX_BUF_SIZE_USER] = {0};
    volatile unsigned int rxHead = 0, rxTail = 0;
#endif



void uart_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;     // USART — альтернативная функция, поэтому включаем AFIO

    // Включение тактирования GPIO и USART
    #if USE_UART_PORT == 1
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN;
    #elif USE_UART_PORT == 2
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
        RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    #elif USE_UART_PORT == 3
        RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
        RCC->APB1ENR |= RCC_APB1ENR_USART3EN;
    #elif USE_UART_PORT == 4
        RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
        RCC->APB1ENR |= RCC_APB1ENR_UART4EN;
    #elif USE_UART_PORT == 5
        RCC->APB2ENR |= RCC_APB2ENR_IOPCEN | RCC_APB2ENR_IOPDEN;
        RCC->APB1ENR |= RCC_APB1ENR_UART5EN;
    #endif

    #ifdef _UART_INTERRUPT
        // NVIC
        NVIC_SetPriority(UART_IRQ, (_UART_PRIORITY << 4) | _UART_SUBPRIORITY);
        NVIC_EnableIRQ(UART_IRQ);
    #endif

    // Настройка GPIO
    gpio_config(UART_GPIO_PORT_TX, UART_TX_PIN, GPIO_AF_PP_50MHz);
    gpio_config(UART_GPIO_PORT_RX, UART_RX_PIN, GPIO_IN_FLOATING);

    // Настройка USART (8 bit, parity none, 1 stop bit)
    UART_PORT->CR1 = 0;            // сброс всех настроек
    UART_PORT->CR2 = 0;
    UART_PORT->CR3 = 0;
    UART_PORT->BRR = SystemCoreClock / UART_BAUD;
    UART_PORT->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;

#ifdef _UART_INTERRUPT
    UART_PORT->CR1 |= USART_CR1_RXNEIE;
#endif
}


void uart_writeChar(char ch)
{
    while (!(UART_PORT->SR & USART_SR_TXE)) {}
    UART_PORT->DR = (ch & 0xFF);
    // ждем завершения
    while (!(UART_PORT->SR & USART_SR_TC)) {}
}

int uart_readChar(void) {
    while (!(UART_PORT->SR & USART_SR_RXNE)) {}
    return (uint8_t)(UART_PORT->DR & 0xFF);
}

size_t uart_write(const char *buf, size_t len)
{
    for (int i = 0; i < len; i++)
    {
        if (buf[i] == '\n') // переводы строки для терминала
            uart_writeChar('\r');
        uart_writeChar(buf[i]);
    }
    return len;
}


#ifdef _UART_INTERRUPT

size_t uart_read(char *buf, size_t len)
{
    size_t count = 0;

    // ждём хотя бы один символ
    while (rxHead == rxTail) {
        __WFI();        // ждем прерывания
    }

    // считываем сколько получится
    while (count < len) {
        if (rxHead == rxTail)
            break;

        char ch = rxBuffer[rxTail];
        rxTail = (rxTail + 1) % RX_BUF_SIZE_USER;
        buf[count++] = ch;

        if (ch == '\n' || ch == '\r')
            break;
    }
    return count;
}


void USART_IRQHandler(USART_TypeDef* USARTx)
{
    if (USARTx->SR & USART_SR_RXNE) {
        char ch = (char) (USARTx->DR & 0xFF);
        unsigned int next = (rxHead + 1) % RX_BUF_SIZE_USER;
        if (next != rxTail) {
            rxBuffer[rxHead] = ch;
            rxHead = next;
        }
        // // echo
        // USARTx->DR = ch; // похоже на гонку
    }
}

// Обработчики IRQ
#if USE_UART_PORT == 1
void USART1_IRQHandler(void) { USART_IRQHandler(USART1); }
#elif USE_UART_PORT == 2
void USART2_IRQHandler(void) { USART_IRQHandler(USART2); }
#elif USE_UART_PORT == 3
void USART3_IRQHandler(void) { USART_IRQHandler(USART3); }
#elif USE_UART_PORT == 4
void UART4_IRQHandler(void)  { USART_IRQHandler(UART4); }
#elif USE_UART_PORT == 5
void UART5_IRQHandler(void)  { USART_IRQHandler(UART5); }
#endif

#else
size_t uart_read(char *buf, size_t len)
{
    size_t count = 0;
    while (count < len)
    {
        while (!(UART_PORT->SR & USART_SR_RXNE)) {}
        char ch = UART_PORT->DR & 0xFF;
        buf[count++] = ch;
        if (ch == '\r' || ch == '\n')
            break;
    }
    return count;
}
#endif // _UART_INTERRUPT
