#pragma once

#include <stdbool.h>

#include "stm32f1xx.h"

#define ANCHOR_LEFT         0
#define ANCHOR_RIGHT        1
#define ANCHOR_CENTER_H     2
#define ANCHOR_TOP          0
#define ANCHOR_BOTTOM       4
#define ANCHOR_CENTER_V     8
#define ANCHOR_FULL_LINE    16
#define ANCHOR_AUTOWRAP     32


typedef enum
{
    BITSTD,
    STANG,
    MIKRO,
    GLCD_UTILS
} font_table_type_t;


typedef struct {
    bool installed;
    unsigned char const *font_table;
    uint8_t width;
    uint8_t height;
    uint8_t start_char;
    uint8_t end_char;
    font_table_type_t table_type;
} font_config_t;

extern font_config_t font_current;


void setFont(const unsigned char *font_table, uint8_t width, uint8_t height, uint8_t start_char, uint8_t end_char, font_table_type_t type);
uint8_t fillCharXY(uint8_t x, uint8_t y, uint8_t c, uint16_t color, uint16_t background);
void drawString(const unsigned char *str, uint8_t x, uint8_t y, uint16_t color, uint16_t background);


uint8_t getCharWidth(unsigned char ch);
uint8_t getStringWidth(const unsigned char *str);

static __inline uint8_t getFontWidth(void) { return font_current.width; }
static __inline uint8_t getFontHeight(void) { return font_current.height; }
