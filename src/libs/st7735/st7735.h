/* vim: set ai et ts=4 sw=4: */
#pragma once

#include "../gpio.h"

//#include "fonts.h"

//#define NoBoundaryCheck           // отключает проверку координат

// Color definitions
/*
#define ST7735_BLACK   0x0000
#define ST7735_BLUE    0x001F
#define ST7735_RED     0xF800
#define ST7735_GREEN   0x07E0
#define ST7735_CYAN    0x07FF
#define ST7735_MAGENTA 0xF81F
#define ST7735_YELLOW  0xFFE0
#define ST7735_WHITE   0xFFFF
*/
#define COLOR565(r, g, b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3))


#define COLOR_BLACK             0x0000
#define COLOR_BLUE              0x0014
#define COLOR_GREEN             0x0540
#define COLOR_CYAN              0x0554
#define COLOR_RED               0xA000
#define COLOR_MAGENTA           0xA014
#define COLOR_BROWN             0xA2A0
#define COLOR_GRAY              0xA554
#define COLOR_DARKGRAY          0x52AA
#define COLOR_LIGHTBLUE         0x52BF
#define COLOR_LIGHTGREEN        0x57EA
#define COLOR_LIGHTCYAN         0x57FF
#define COLOR_LIGHTRED          0xFAAA
#define COLOR_LIGHTMAGENTA      0xFABF
#define COLOR_YELLOW            0xFFE0
#define COLOR_WHITE             0xFFFF






#define _SPI_PORT 2
#include <stdint.h>

#if _SPI_PORT == 1
        #define SPI_PORT      SPI1
        #define SPI_SCK_PIN   5U        // PA5
        #define SPI_MOSI_PIN  7U        // PA7
        #define SPI_GPIO_PORT GPIOA
  #elif _SPI_PORT == 2
        #define SPI_PORT      SPI2
        #define SPI_SCK_PIN   13U       // PB13
        #define SPI_MOSI_PIN  15U       // PB15
        #define SPI_GPIO_PORT GPIOB
  #elif _SPI_PORT == 3
        #define SPI_PORT      SPI3
        #define SPI_SCK_PIN   3U        // PB3  (JTDO)
        #define SPI_MOSI_PIN  5U        // PB5
        #define SPI_GPIO_PORT GPIOB
#endif


#define ST7735_RST_PORT      GPIOB
#define ST7735_RST_PIN       2U
#define ST7735_CS_PORT       GPIOB
#define ST7735_CS_PIN        1U
#define ST7735_A0_PORT       GPIOB
#define ST7735_A0_PIN        0U



// AliExpress/eBay 1.8" display, default orientation
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 160
#define LCD_DELTA_X 0
#define LCD_DELTA_Y 0
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MY)
*/

// AliExpress/eBay 1.8" display, rotate right
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  160
#define LCD_HEIGHT 128
#define LCD_DELTA_X 0
#define LCD_DELTA_Y 0
#define ST7735_ROTATION (ST7735_MADCTL_MY | ST7735_MADCTL_MV)
*/

// AliExpress/eBay 1.8" display, rotate left
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  160
#define LCD_HEIGHT 128
#define LCD_DELTA_X 0
#define LCD_DELTA_Y 0
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MV)
*/

// AliExpress/eBay 1.8" display, upside down
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 160
#define LCD_DELTA_X 0
#define LCD_DELTA_Y 0
#define ST7735_ROTATION (0)
*/

// WaveShare ST7735S-based 1.8" display, default orientation
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 160
#define LCD_DELTA_X 2
#define LCD_DELTA_Y 1
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MY | ST7735_MADCTL_RGB)
*/

// WaveShare ST7735S-based 1.8" display, rotate right
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  160
#define LCD_HEIGHT 128
#define LCD_DELTA_X 1
#define LCD_DELTA_Y 2
#define ST7735_ROTATION (ST7735_MADCTL_MY | ST7735_MADCTL_MV | ST7735_MADCTL_RGB)
*/

// WaveShare ST7735S-based 1.8" display, rotate left
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  160
#define LCD_HEIGHT 128
#define LCD_DELTA_X 1
#define LCD_DELTA_Y 2
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MV | ST7735_MADCTL_RGB)
*/

// WaveShare ST7735S-based 1.8" display, upside down
/*
#define ST7735_IS_160X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 160
#define LCD_DELTA_X 2
#define LCD_DELTA_Y 1
#define ST7735_ROTATION (ST7735_MADCTL_RGB)
*/



// 1.44" display, default orientation
/*
#define ST7735_IS_128X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 128
#define LCD_GRAMWIDTH 128
#define LCD_GRAMHEIGH 128     //160
#define LCD_NORM_X    2
#define LCD_NORM_Y    1
#define LCD_RIGHT_X   3
#define LCD_RIGHT_Y   2
#define LCD_UPSIDE_X  2
#define LCD_UPSIDE_Y  3
#define LCD_LEFT_X    1
#define LCD_LEFT_Y    2
*/

// 1.8" display, default orientation
#define ST7735_IS_160X128 1
#define LCD_WIDTH         128
#define LCD_HEIGHT        160
#define LCD_GRAMWIDTH     128
#define LCD_GRAMHEIGH     160
#define LCD_NORM_X    0
#define LCD_NORM_Y    0
#define LCD_RIGHT_X   0
#define LCD_RIGHT_Y   0
#define LCD_UPSIDE_X  0
#define LCD_UPSIDE_Y  0
#define LCD_LEFT_X    0
#define LCD_LEFT_Y    0





// 1.44" display, rotate right
/*
#define ST7735_IS_128X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 128
#define LCD_DELTA_X 3
#define LCD_DELTA_Y 2
#define ST7735_ROTATION (ST7735_MADCTL_MY | ST7735_MADCTL_MV | ST7735_MADCTL_BGR)
*/

// 1.44" display, rotate left
/*
#define ST7735_IS_128X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 128
#define LCD_DELTA_X 1
#define LCD_DELTA_Y 2
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MV | ST7735_MADCTL_BGR)
*/

// 1.44" display, upside down
/*
#define ST7735_IS_128X128 1
#define LCD_WIDTH  128
#define LCD_HEIGHT 128
#define LCD_DELTA_X 2
#define LCD_DELTA_Y 1
#define ST7735_ROTATION (ST7735_MADCTL_BGR)
*/

// mini 160x80 display (it's unlikely you want the default orientation)
/*
#define ST7735_IS_160X80 1
#define LCD_DELTA_X 26
#define LCD_DELTA_Y 1
#define LCD_WIDTH  80
#define LCD_HEIGHT 160
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MY | ST7735_MADCTL_BGR)
*/

// mini 160x80, rotate left
/*
#define ST7735_IS_160X80 1
#define LCD_DELTA_X 1
#define LCD_DELTA_Y 26
#define LCD_WIDTH  160
#define LCD_HEIGHT 80
#define ST7735_ROTATION (ST7735_MADCTL_MX | ST7735_MADCTL_MV | ST7735_MADCTL_BGR)
*/

// mini 160x80, rotate right
/*
#define ST7735_IS_160X80 1
#define LCD_DELTA_X 1
#define LCD_DELTA_Y 26
#define LCD_WIDTH  160
#define LCD_HEIGHT 80
#define ST7735_ROTATION (ST7735_MADCTL_MY | ST7735_MADCTL_MV | ST7735_MADCTL_BGR)
*/


extern uint8_t ScrWidth;       // ширина и высота экрана
extern uint8_t ScrHeight;

// call before initializing any SPI devices

void ST7735_Init(void);

static __inline uint8_t getScreenWidth(void) { return ScrWidth; }
static __inline uint8_t getScreenHeight(void) { return ScrHeight; }

void lcd_SetScrollArea(uint16_t tfa, uint16_t bfa);
void lcd_SetRotation(uint8_t m);
void lcd_ColorSpace(uint8_t cspace);
void lcd_SleepMode(char mode);
uint16_t lcd_rgb2col(uint8_t r, uint8_t g, uint8_t b);
void lcd_col2rgb(uint16_t col, uint8_t *r, uint8_t *g, uint8_t *b);
void lcd_InvertColors(char invert);

void lcd_Pixel(uint8_t x, uint8_t y, uint16_t color);

void lcd_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);
void lcd_FillScreen(uint16_t color);

void lcd_DrawBitmap(uint8_t x, uint8_t y, const uint16_t* bmp);
void lcd_Line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
void lcd_VLine(uint8_t x, uint8_t y, uint8_t len, uint16_t color);
void lcd_HLine(uint8_t x, uint8_t y, uint8_t len, uint16_t color);
void lcd_FillCircle(uint8_t x, uint8_t y, uint8_t radius, uint16_t color);
void lcd_Circle(uint8_t x, uint8_t y, uint8_t radius, uint16_t color);
void lcd_Rect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color);
void lcd_RectThick(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t tx, uint8_t ty, uint16_t color);


void drawDataStart(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void drawDataFinish(void);
void drawDataNextW(uint16_t d);

