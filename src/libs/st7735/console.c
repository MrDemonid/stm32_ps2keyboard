#include <stdbool.h>
#include <stddef.h>

#include "console.h"

#include "fonts.h"
#include "st7735.h"
#include "text.h"

static int curX, curY;
static int width, height;
static uint16_t color;
static uint16_t background;

static bool isOutY() {
    return curY > height - getFontHeight();
}

void con_init(void) {
    if (!font_current.installed) {
        selectFont(FONT_8x12);
    }
    curX = curY = 0;
    width = getScreenWidth();
    height = getScreenHeight();
    color = COLOR_WHITE;
    background = COLOR_BLACK;
    con_clear();
}

void con_clear(void) {
    lcd_FillScreen(background);
}

size_t con_write(const char* buf, size_t len) {
    if (!buf || !len)
        return 0;
    int count = 0;

    while (len--) {
        char curChar = *buf++;
        count++;
        switch (*buf) {
            case '\n':
                curX = 0;
                curY += getFontHeight();
                if (isOutY())
                    return count;
                break;

            case '\r':
                curX = 0;
                break;

            case '\t':
                curX += getCharWidth(' ') * TAB_SIZE;
                if (curX >= width) {
                    curX = 0;
                    curY += getFontHeight();
                    if (isOutY())
                        return count;
                }
                break;

            default:
                curX += fillCharXY(curX, curY, curChar, color, background);
                if (curX >= width) {
                    curX = 0;
                    curY += getFontHeight();
                    if (isOutY())
                        return count;
                }
        }
    }
    return count;
}
