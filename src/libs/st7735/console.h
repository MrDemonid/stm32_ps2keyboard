#pragma once

#include <stddef.h>


#define TAB_SIZE 2


void con_init(void);

void con_clear(void);
size_t con_write(const char* buf, size_t len);
