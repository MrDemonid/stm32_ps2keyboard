#include "stm32f1xx.h"
//#include <stdint.h>
//#include <stdbool.h>
#include "st7735.h"
#include "fonts.h"
#include "text.h"


#define TAB_SIZE 2

font_config_t font_current;



void setFont(const unsigned char *font_table, uint8_t width, uint8_t height, uint8_t start_char, uint8_t end_char, font_table_type_t type)
{
    font_current.installed = true;
    font_current.font_table = font_table;
    font_current.width = width;
    font_current.height = height;
    font_current.start_char = start_char;
    font_current.end_char = end_char;
    font_current.table_type = type;
}


uint8_t fillCharXY(uint8_t x, uint8_t y, uint8_t c, uint16_t color, uint16_t background)
{
    uint8_t i,j, cbit;
    uint8_t dat;
    const unsigned char *ptr;

    if (c < font_current.start_char || c > font_current.end_char)
        c = font_current.start_char;

    if (font_current.table_type == BITSTD)
    {
        ptr = font_current.font_table + ((c - font_current.start_char) * font_current.height);
        lcd_DrawDataStart(x, y, font_current.width, font_current.height);
        for (j = 0; j < font_current.height; j++)
        {
            if (y+j >= ScrHeight)
                break;
            dat = *ptr++;
            for (i = 0; i < font_current.width; i++)
            {
                if (x+i >= ScrWidth)
                    break;
                if (dat & 0x80)
                    lcd_DrawDataNextW(color);
                else
                    lcd_DrawDataNextW(background);
                dat <<= 1;
            }
        }
        lcd_DrawDataFinish();
        return font_current.width;

    } else if (font_current.table_type == STANG) { // TODO !!!! use handler here !!!!!!!!!!!!!!!!
        // Font table in Pascal Stang format (single byte height with with no width specifier)
        // Maximum height of 8 bits only

        lcd_DrawDataStart(x, y, font_current.width, font_current.height);

        for (j = 0; j < font_current.height; j++)
        {
            for (i = 0; i < font_current.width; i++)
            {
                ptr = font_current.font_table + ((c - font_current.start_char) * (font_current.width)) + i;
                dat = *ptr;
                // Set pixel color for each bit of the column (8-bits)
                if (x+i >= ScrWidth || y+j >= ScrHeight)
                    return 0;
                if (dat & (1 <<j))
                    lcd_DrawDataNextW(color);
                else
                    lcd_DrawDataNextW(background);
            }
        }
        lcd_DrawDataFinish();
        // Always return how many pixels of width were written. Here for "stang" format fonts, it is always fixed
        return font_current.width;

    } else if (font_current.table_type == MIKRO)
    {
        /* Font table in MikroElecktronica format
           - multi row fonts allowed (more than 8 pixels high)
           - variable width fonts allowed
           a complete column is written before moving to the next */

        uint8_t var_width;
        uint8_t bytes_high;
        uint8_t bytes_per_char;

        if (font_current.height & 7)
            bytes_high = font_current.height / 8 + 1;
        else
            bytes_high = font_current.height / 8;

        bytes_per_char = font_current.width * bytes_high + 1; // The +1 is the width byte at the start
        ptr = font_current.font_table + (c - font_current.start_char) * bytes_per_char;
        // The first byte per character is always the width of the character
        var_width = *ptr++;
        if (x+var_width >= ScrWidth || y+font_current.height >= ScrHeight)
            return 0;
        lcd_DrawDataStart(x, y, var_width, bytes_high*8);
        for (j = 0; j < bytes_high; j++)
        {
            for (cbit = 0; cbit < 8; cbit++)
            {
                // We should not write if the y bit exceeds font height
                if ((j*8 + cbit) >= font_current.height)
                    break;

                for (i = 0; i < var_width; i++)
                {

                    dat = *(ptr + i*bytes_high + j);
                        if (dat & (1 << cbit))
                            lcd_DrawDataNextW(color);
                        else
                            lcd_DrawDataNextW(background);
                }
            }
        }
        lcd_DrawDataFinish();
        return var_width;
    } else {
        // Don't recognise the font table
        return 0;
    }
}



uint8_t getCharWidth(unsigned char ch)
{
    uint8_t bytes_high;
    uint8_t bytes_per_char;
    const unsigned char *p;

    if (ch < font_current.start_char || ch > font_current.end_char)
        return 0;
    if (font_current.table_type == BITSTD)
    {
        return getFontWidth();
    } else if (font_current.table_type == STANG)
    {
        return getFontWidth();
    } else if (font_current.table_type == MIKRO)
    {
        if (font_current.height & 7)
            bytes_high = font_current.height / 8 + 1;
        else
            bytes_high = font_current.height / 8;

        bytes_per_char = font_current.width * bytes_high + 1; // The +1 is the width byte at the start
        p = font_current.font_table + (ch - font_current.start_char) * bytes_per_char;
        // The first byte per character is always the width of the character
        return *p;
    }
    return 0;
}

uint8_t getStringWidth(const unsigned char *str)
{
    const unsigned char *t = str;
    uint16_t len = 0;

    while (*t)
    {
        len += getCharWidth(*t);
        t++;
        if (len > ScrWidth)
        {
            len = ScrWidth;
            break;
        }
    }
    return len;
}


void drawString(const unsigned char *str, uint8_t x, uint8_t y, uint16_t color, uint16_t background)
{
    uint8_t ch;

    while ((ch = *str++) != 0)
    {
        fillCharXY(x, y, ch, color, background);
        x += getCharWidth(ch);
    }
}

/*
uint8_t getFontWidth(void)
{
   return font_current.width;
}

uint8_t getFontHeight(void)
{
    return font_current.height;
}
*/