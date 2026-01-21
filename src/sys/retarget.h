#pragma once

#define DEV_UART            0       // in/out to UART
#define DEV_ST7735          1       // in - NULL, out - LCD ST7735
#define DEV_COMBO           3       // in - UART, out - LCD ST7735

/**
 * Выбор устройств для _read() и _write()
 * @param dev - тип устройства (DEV_XXXX), по умолчанию UART.
 */
void io_set_device(int dev);

