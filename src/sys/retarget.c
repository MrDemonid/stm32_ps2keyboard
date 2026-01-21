/*
 * Переопределение стандартного I/O на свои устройства (ABI hooks).
 */

#include <unistd.h>
#include "../libs/uart.h"
#include "../libs/st7735/console.h"
#include "retarget.h"


typedef struct {
    size_t (*write)(const char* buf, size_t len);
    size_t (*read)(char* buf, size_t len);
} dev_io_t;


#define WEAK __attribute__ ((weak))


static dev_io_t dev_uart = {
    .write = uart_write,
    .read = uart_read
};

static dev_io_t dev_st7735 = {
    .write = con_write,
    .read = NULL
};

static dev_io_t dev_con_uart_combo = {
    .write = con_write,
    .read = uart_read
};


static dev_io_t *current_dev = &dev_uart;


void io_set_device(int dev) {
    switch (dev) {
        case DEV_ST7735:
            current_dev = &dev_st7735;
            break;
        case DEV_COMBO:
            current_dev = &dev_con_uart_combo;
            break;
        default:
            current_dev = &dev_uart;
            break;
    }
}


WEAK int _close(int file) { return -1; }
WEAK int _lseek(int file, int ptr, int dir) { return 0; }
WEAK int _fstat(int file, void *st) { return 0; }
WEAK int _isatty(int file) { return 1; }

WEAK size_t _write(int file, const char *ptr, size_t len)
{
    if (file == STDOUT_FILENO || file == STDERR_FILENO)
        if (current_dev && current_dev->write)
            return current_dev->write(ptr, len);
    return -1;
}

WEAK size_t _read(int file, char *ptr, size_t len)
{
    if (file == STDIN_FILENO)
        if (current_dev && current_dev->read)
            return current_dev->read(ptr, len);
    return -1;
}


