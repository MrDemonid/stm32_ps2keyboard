#include <stdbool.h>
#include <stddef.h>

#include "console.h"

#include "fonts.h"
#include "st7735.h"
#include "text.h"

static int curX, curY;
static uint16_t color;
static uint16_t background;
static uint16_t scroll_y;


/*
 * Прокрутка экрана вверх на одну строку.
 */
static void scroll_up(void) {
    scroll_y += getFontHeight();
    if (scroll_y >= lcd_GetGranHeight())
        scroll_y -= lcd_GetGranHeight();

    lcd_SetScrollStart(scroll_y);

    // очистить новую нижнюю строку
    uint16_t y = (scroll_y + lcd_GetScreenHeight() - getFontHeight()) % lcd_GetGranHeight();
    lcd_FillRect(0, y, lcd_GetScreenWidth(), getFontHeight(), background);
}


static bool isOutY() {
    return curY > lcd_GetScreenHeight() - getFontHeight();
}

void con_init(void) {
    lcd_SetOrientation(LCD_LANDSCAPE_LEFT);

    if (!font_current.installed) {
        selectFont(FONT_8x12);
    }
    color = COLOR_WHITE;
    background = COLOR_BLUE;
    lcd_SetScrollArea(0, 0);        // вся область экрана доступна для скролла
    con_clear();
}

void con_clear(void) {
    curX = curY = 0;
    scroll_y = 0;
    lcd_FillScreen(background);
}


static void next_line(void) {
    curX = 0;

    if (curY + getFontHeight() >= lcd_GetScreenHeight()) {
        scroll_up();
        curY = lcd_GetScreenHeight() - getFontHeight();
    } else {
        curY += getFontHeight();
    }
}

size_t con_write(const char* buf, size_t len) {
    if (!buf || !len)
        return 0;
    int count = 0;

    while (len--) {
        char curChar = *buf++;
        count++;
        switch (curChar)
            {
            case '\n':
                next_line();
                break;

            case '\r':
                curX = 0;
                break;

            case '\t':
                curX += getCharWidth(' ') * TAB_SIZE;
                if (curX >= lcd_GetScreenWidth()) {
                    next_line();
                }
                break;

            default:
                uint16_t realY = curY + scroll_y;
                if (realY >= lcd_GetGranHeight())
                    realY -= lcd_GetGranHeight();
                curX += fillCharXY(curX, realY, curChar, color, background);
                if (curX >= lcd_GetScreenWidth()) {
                    next_line();
                }
        }
    }
    return count;
}
