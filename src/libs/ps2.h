#pragma once

#include <stdint.h>
#include "gpio.h"


#define DATA_PIN_PORT           GPIOB
#define DATA_PIN_NO             10
#define DATA_PIN                BIT(DATA_PIN_NO)    // PB10
#define CLOCK_PIN_PORT          GPIOB
#define CLOCK_PIN_NO            11
#define CLOCK_PIN               BIT(CLOCK_PIN_NO)   // PB11
#define PS2_IRQ                 EXTI_PR_PR11


       
// флаги состояния клавиш-переключателей
#define FL_SCROLLLOCK           0x0001
#define FL_NUMLOCK              0x0002
#define FL_CAPSLOCK             0x0004
#define FL_PAUSE                0x0008
#define FL_LSHIFT               0x0100
#define FL_RSHIFT               0x0200
#define FL_LCONTROL             0x0400
#define FL_RCONTROL             0x0800
#define FL_LALT                 0x1000
#define FL_RALT                 0x2000
#define FL_INSERT               0x4000
#define FL_SYSREQ               0x8000


void ps2_init();
void ps2_clock_update(char clock_state, char data_state);
void ps2_update_leds(void);

uint8_t ps2_getc(void);
uint8_t ps2_kbhit(void);         // return > 0 если в буфере есть нажатые клав.
uint16_t ps2_getflags(void);

uint8_t ps2_reset(void);


