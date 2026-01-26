#include "ps2.h"
#include "timebase.h"

#include <stdio.h>

#include "cmsis_gcc.h"
#include "isr.h"
#include "stm32f103xb.h"

#include "uart.h"


void decode ( uint8_t sc );
void put_kbbuff(uint8_t c, uint8_t scanCode);



typedef enum
{
    RECEIVE,
    SENDING,
    WAITACK
} PROTOCOL_STATE;



// размер буфера клавиатуры
#define BUFF_SIZE               24

static volatile uint8_t kb_buffer[BUFF_SIZE];
static volatile uint8_t kb_head, kb_tail;


/*
  local datas
*/
static volatile PROTOCOL_STATE irq_mode;

// пересыл данных на устройство
static volatile uint8_t bit_index_send; // номер отсылаемого бита
static volatile uint8_t send_ack;       // байт подтверждения приема от устройства
static volatile uint8_t send_parity;    // бит четности передаваемого байта
static volatile uint8_t send_byte;      // отсылаемый байт (портится)


// прием данных с устройства
static volatile uint8_t bit_index_rcv;  // номер принимаемого бита
static volatile uint8_t rcv_start;      // старт-бит
static volatile uint8_t rcv_stop;       // стоп-бит
static volatile uint8_t rcv_parity;     // бит четности принимаемого байта
static volatile uint8_t rcv_byte;       // принятый байт


static volatile uint32_t rcv_last_ms;  // время последнего вызова прерывания



/*****************************************************************************

  Данные для преобразования скан-кодов в символьный вид

******************************************************************************/

#define FL_EXTENDED             1   // флаг нажатия клавиши расширенной или доп. клавиатуры


#define OP_START                0   // начало декодирования
#define OP_F0                   1   // пришел код F0
#define OP_E0                   2   // пришел код E0
#define OP_E1                   3   // пришел код E1


static uint8_t kbd_Operation;
static uint8_t kbd_Status;

// Флаги клавиш переключателей - KB_FLAGS_XXX
static volatile uint16_t keySwitchFlags;

static const uint8_t pauseCode[] = {0x14, 0x77, 0xE1, 0xF0, 0x14, 0xF0, 0x77, 0x00};
static const uint8_t *pausePtr;
static uint8_t pauseCrc;


// Массив для получения малых лат. букв из скан-кодов
static const uint8_t symbTable [] =
{
// 0     1     2     3     4     5     6     7     8     9     a     b     c     d     e     f
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09,  '`', 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00,  'q',  '1', 0x00, 0x00, 0x00,  'z',  's',  'a',  'w',  '2', 0x00,
 0x00,  'c',  'x',  'd',  'e',  '4',  '3', 0x00, 0x00,  ' ',  'v',  'f',  't',  'r',  '5', 0x00,
 0x00,  'n',  'b',  'h',  'g',  'y',  '6', 0x00, 0x00, 0x00,  'm',  'j',  'u',  '7',  '8', 0x00,
 0x00,  ',',  'k',  'i',  'o',  '0',  '9', 0x00, 0x00,  '.',  '/',  'l',  ';',  'p',  '-', 0x00,
 0x00, 0x00, 0x27, 0x00,  '[',  '=', 0x00, 0x00, 0x00, 0x00, 0x0d,  ']', 0x00, '\\', 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0xFF, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00,
 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x1b, 0x00, 0x00,  '+', 0xFF,  '-',  '*', 0xFF, 0x00, 0x00
};

// Массив для получения заглавных (Shifted) лат. букв из скан-кодов
static const uint8_t shiftTable [] =
{
// 0     1     2     3     4     5     6     7     8     9     a     b     c     d     e     f
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09,  '~', 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00,  'Q',  '!', 0x00, 0x00, 0x00,  'Z',  'S',  'A',  'W',  '@', 0x00,
 0x00,  'C',  'X',  'D',  'E',  '$',  '#', 0x00, 0x00,  ' ',  'V',  'F',  'T',  'R',  '%', 0x00,
 0x00,  'N',  'B',  'H',  'G',  'Y',  '^', 0x00, 0x00, 0x00,  'M',  'J',  'U',  '&',  '*', 0x00,
 0x00,  '<',  'K',  'I',  'O',  ')',  '(', 0x00, 0x00,  '>',  '?',  'L',  ':',  'P',  '_', 0x00,
 0x00, 0x00, 0x22, 0x00,  '{',  '+', 0x00, 0x00, 0x00, 0x00, 0x0d,  '}', 0x00,  '|', 0x00, 0x00,
 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00,  '1', 0x00,  '4',  '7', 0x00, 0x00, 0x00,
  '0',  '.',  '2',  '5',  '6',  '8', 0x1b, 0x00, 0x00,  '+',  '3',  '-',  '*',  '9', 0x00, 0x00
};


static void ps2_gpio_init(void)
{
    // тактирование GPIOB
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    // DATA & CLOCK
    gpio_config(DATA_PIN_PORT, DATA_PIN_NO, GPIO_OUT_OD_2MHz);
    gpio_config(CLOCK_PIN_PORT, CLOCK_PIN_NO, GPIO_OUT_OD_2MHz);

    // отпускаем линию (лог.1 через pull-up)
    GPIOB->BSRR = DATA_PIN;
    GPIOB->BSRR = CLOCK_PIN;
}

static void ps2_isr_init(void) {
    // тактирование AFIO
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPBEN;

    // PB11 как input floating
    gpio_config(CLOCK_PIN_PORT, CLOCK_PIN_NO, GPIO_IN_FLOATING);

    // setup ISR
    isr_exti_attach(CLOCK_PIN_PORT, CLOCK_PIN_NO, false, true, 0);
}

/*
  настройка пинов PS2 и данных модуля
*/
void ps2_init()
{
    ps2_gpio_init();

    bit_index_rcv  = 0;
    rcv_last_ms = tick_ms();
    keySwitchFlags = 0;                 // индикаторы погашены

    // инициализация буфера и декодировщика скан-кодов
    kb_head = 0;
    kb_tail = 0;
    kbd_Operation = OP_START;

    ps2_isr_init();
}

// TODO: найти точные таймауты!!!
void ps2_send_byte(uint8_t cmd)
{
    while (tick_ms() - rcv_last_ms < 20) {}
    __disable_irq();
    bit_index_send = 0xFF;              // защита от ложного входа в прерывание
    irq_mode = SENDING;
    __enable_irq();

    DATA_PIN_PORT->BSRR  = DATA_PIN;        // data = 1
    CLOCK_PIN_PORT->BSRR = CLOCK_PIN;       // clk  = 1

    send_parity = 1;
    send_byte = cmd;
    send_ack = 0xFF;
    delay_us(300);

    // подаем запрос на передачу данных
    CLOCK_PIN_PORT->BRR = CLOCK_PIN;        // clk  = 0
    delay_us(300);

    // выставляем старт-бит
    DATA_PIN_PORT->BRR = DATA_PIN;          // data = 0
    delay_us(10);

    // передаем управление устройству
    __disable_irq();
    bit_index_send = 1;
    CLOCK_PIN_PORT->BSRR = CLOCK_PIN;       // clk  = 1
    __enable_irq();
}


void clock_update_send(char clock_state, char data_state)
{
    if (clock_state != 0)
        return;

    switch (bit_index_send)
    {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            // gpio_toggle(GPIOB, GPIO10);
            if (send_byte & 0x01)
                DATA_PIN_PORT->BSRR = DATA_PIN;
            else
                DATA_PIN_PORT->BRR = DATA_PIN;
            send_parity ^= (send_byte & 0x01);
            send_byte >>= 1;
            //debug_print("sent bit %d\n",bit_index_send);
            bit_index_send++;
            break;

        case 9:
            // parity bit
            if (send_parity)
            {
                DATA_PIN_PORT->BSRR = DATA_PIN;
            }
            else
            {
                DATA_PIN_PORT->BRR = DATA_PIN;
            }
            // debug_print("sent parity\n");
            bit_index_send++;
            break;

        case 10:
            // stop bit
            DATA_PIN_PORT->BSRR = DATA_PIN;
            bit_index_send++;
            break;

        case 11:
            if (data_state == 0) // ACK bit ok
            {
                // переходим в режим приема ответа от устройства
                irq_mode = WAITACK;
            }
            else
            {
                // ошибка, переходим в режим приема данных
                send_ack = 0xfd;
                irq_mode = RECEIVE;
            }
            bit_index_send++;
            break;
    }
}

void receive_reset()
{
    bit_index_rcv = 0xFF;
    irq_mode = RECEIVE;
    // и сбрасываем буфер
    kb_head = 0;
    kb_tail = 0;
    kbd_Operation = OP_START;
    __enable_irq();
}


void clock_update_receive(char data_state)
{
    if (tick_ms() - rcv_last_ms > 20)
    {
        // с момента последнего вызова прошло больше 20 мсек
        // значит начинаем прием байта заново
        bit_index_rcv  = 0;
    }
    rcv_last_ms = tick_ms();


    switch (bit_index_rcv)
    {
        case 0:
            rcv_start = data_state;
            if (rcv_start != 0)
            {
                bit_index_rcv = 0xFF;   // прерываем прием посылки, до следующей
                return;
            }
            rcv_parity = 1;
            rcv_byte  = 0;
            bit_index_rcv++;
            break;

        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            // data bits
            rcv_byte |= (data_state << (bit_index_rcv-1));
            rcv_parity ^= (data_state & 0x01);
            bit_index_rcv++;
            break;

        case 9:
            // parity bit
            rcv_parity ^= (data_state & 0x01);
            bit_index_rcv++;
            break;

        case 10:
            // stop bit
            rcv_stop = data_state;

            // received all bits: start + 8 datas + parity + stop
            if (rcv_start == 0 && rcv_stop == 1 && rcv_parity == 0)
            {
                if (irq_mode == RECEIVE)
                {
                    decode(rcv_byte);

                } else if (irq_mode == WAITACK)
                {
                    send_ack = rcv_byte;
                }

                bit_index_rcv = 0;
            }
            else
            {
                // прерываем прием посылки, до следующей
                receive_reset();
            }
            rcv_byte = 0;
            irq_mode = RECEIVE;
            break;
    }
}


void ps2_clock_update(char clock_state, char data_state)
{
    if (irq_mode == SENDING)
    {
        clock_update_send(clock_state, data_state);
    }
    else
    {
        if (clock_state == 0)
        {
            clock_update_receive(data_state);
        }
    }
}

void ps2_sendcmd(uint8_t cmd)
{
    ps2_send_byte(cmd);
    uint32_t start = tick_ms();
    // ждем результата посылки
    while (send_ack == 0xFF && tick_ms()-start < 40);
}


void ps2_update_leds(void)
{
    ps2_sendcmd(0xED);
    // смотрим результат
    if (send_ack == 0xFA)
    {
        // все ОК, отсылаем байт статуса LED
        ps2_sendcmd(keySwitchFlags & (FL_SCROLLLOCK|FL_NUMLOCK|FL_CAPSLOCK));
        if (send_ack != 0xFA)
        {
            receive_reset();
        }
    } else
    {
        receive_reset();
    }
}


// преобразование сканкода
void decode(uint8_t scanCode)
{
    uint8_t ch, up;

    switch (kbd_Operation)
    {
        case OP_START: // начало пакета, ожидаем любой символ
            kbd_Status = 0;
            switch (scanCode)
            {
                case 0xF0: kbd_Operation = OP_F0; break;
                case 0xE0: kbd_Operation = OP_E0; break;
                case 0xE1: kbd_Operation = OP_E1; pausePtr = &pauseCode[0]; pauseCrc = 0; break;
                case 0x11: keySwitchFlags |= FL_LALT; break;
                case 0x14: keySwitchFlags |= FL_LCONTROL; break;
                case 0x12: keySwitchFlags |= FL_LSHIFT; break;
                case 0x59: keySwitchFlags |= FL_RSHIFT; break;
                case 0x58: keySwitchFlags ^= FL_CAPSLOCK; break;
                case 0x77: keySwitchFlags ^= FL_NUMLOCK; break;
                case 0x7E: keySwitchFlags ^= FL_SCROLLLOCK; break;
                case 0x83: put_kbbuff(0, scanCode); break; // особый случай - F7, выход за пределы таблицы

                default:
                    ch = symbTable[scanCode];
                    up = 0;
                    if (keySwitchFlags & (FL_RSHIFT|FL_LSHIFT))
                        up = 1;

                    if (ch == 0xFF)
                    {
                        // цифровая клавиатура
                        if (keySwitchFlags & FL_NUMLOCK)
                        {
                            ch = shiftTable[scanCode];
                        } else {
                            ch = 0;
                        }
                    } else
                    {
                        if ((ch < '0' || ch > '9') && ch != '`' && ch != '-' && ch != '=')
                        {
                            if (keySwitchFlags & (FL_CAPSLOCK))
                                up ^= 1;
                        }
                        if (up)
                            ch = shiftTable[scanCode];
                    }
                    put_kbbuff(ch, scanCode);
                    break;
            }
            break;


        case OP_F0: // проверяем клавиши-переключатели и завершаем прием пакета
            if (kbd_Status & FL_EXTENDED)
            {
                switch (scanCode)
                {
                    case 0x14: keySwitchFlags &= ~FL_RCONTROL; break;
                    case 0x11: keySwitchFlags &= ~FL_RALT; break;
                    default: break;
                }
            } else {
                switch (scanCode)
                {
                    case 0x14: keySwitchFlags &= ~FL_LCONTROL; break;
                    case 0x12: keySwitchFlags &= ~FL_LSHIFT; break;
                    case 0x59: keySwitchFlags &= ~FL_RSHIFT; break;
                    case 0x11: keySwitchFlags &= ~FL_LALT; break;
                    default: break;
                }
            }
            kbd_Operation = OP_START;
            break;

        case OP_E0: // нажата клавиша расш. клавиатуры
            kbd_Status |= FL_EXTENDED;
            kbd_Operation = OP_START;
            switch (scanCode)
            {
                case 0xF0: kbd_Operation = OP_F0; break;
                case 0x12: break;
                case 0x70: keySwitchFlags ^= FL_INSERT; break;
                case 0x11: keySwitchFlags |= FL_RALT; break;
                case 0x14: keySwitchFlags |= FL_RCONTROL; break;
                case 0x4A: put_kbbuff('/', scanCode); break;
                case 0x5A: put_kbbuff(0x0D, scanCode); break;
                default:   put_kbbuff(0, scanCode); break;
            }
            break;

        case OP_E1:
            if (*pausePtr != scanCode)
                pauseCrc++;
            pausePtr++;
            if (*pausePtr == 0x00)
            {
                if (pauseCrc == 0)
                {
                    keySwitchFlags ^= FL_PAUSE;
                }
                kbd_Operation = OP_START;
            }
            break;

        default:
            kbd_Operation = OP_START;
            break;

    }
}


void put_kbbuff(uint8_t c, uint8_t scanCode)
{
    uint8_t i;

    i = kb_head+1;
    if (i >= BUFF_SIZE)
        i = 0;
    if (i != kb_tail)
    {
        kb_buffer[i] = c;
        kb_head = i;
    }

    i++;
    if (i >= BUFF_SIZE)
        i = 0;
    if (i != kb_tail)
    {
        kb_buffer[i] = scanCode;
        kb_head = i;
    }
}


uint16_t ps2_getflags(void)
{
    return keySwitchFlags;
}

uint8_t ps2_getc(void)
{
    uint8_t result,i;

    while (kb_tail == kb_head) {}

    i = kb_tail + 1;

    if (i >= BUFF_SIZE)
        i = 0;

    result = kb_buffer[i];
    kb_tail = i;
    return result;
}


uint8_t ps2_kbhit(void)
{
    if (kb_tail != kb_head)
        return 1;
    return 0;                 // буфер пуст
}



