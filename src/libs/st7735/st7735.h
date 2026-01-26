/* st7735.h */
#pragma once

#include <stdint.h>
#include "../gpio.h"

/*
 * Настройки модуля
 */
#define ST7735_IS_160X128
// #define ST7735_IS_128X128
// #define ST7735_IS_160X80

#define SPI_PORT_LCD 2          // use SPI2


/*
 * Color definitions
 */
typedef enum {
    COLORSPACE_RGB = 0,
    COLORSPACE_GBR = 1
} colorspace_t;

/*
 * Screen orientation definitions
 */
typedef enum {
    LCD_PORTRAIT = 0,
    LCD_LANDSCAPE_LEFT = 1,
    LCD_PORTRAIT_INVERTED = 2,
    LCD_LANDSCAPE_RIGHT = 3
} lcd_orientation_t;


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



#if SPI_PORT_LCD == 1
        #define SPI_PORT      SPI1
        #define SPI_SCK_PIN   5U        // PA5
        #define SPI_MOSI_PIN  7U        // PA7
        #define SPI_GPIO_PORT GPIOA
  #elif SPI_PORT_LCD == 2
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


#ifdef ST7735_IS_160X128
    #define LCD_WIDTH           128
    #define LCD_HEIGHT          160
    #define LCD_GRAMWIDTH       128
    #define LCD_GRAMHEIGH       160
    #define LCD_NORM_X          0
    #define LCD_NORM_Y          0
    #define LCD_RIGHT_X         0
    #define LCD_RIGHT_Y         0
    #define LCD_UPSIDE_X        0
    #define LCD_UPSIDE_Y        0
    #define LCD_LEFT_X          0
    #define LCD_LEFT_Y          0
#elif ST7735_IS_128X128
    #define LCD_WIDTH           128
    #define LCD_HEIGHT          128
    #define LCD_GRAMWIDTH       128
    #define LCD_GRAMHEIGH       128
    #define LCD_NORM_X          2
    #define LCD_NORM_Y          1
    #define LCD_RIGHT_X         3
    #define LCD_RIGHT_Y         2
    #define LCD_UPSIDE_X        2
    #define LCD_UPSIDE_Y        3
    #define LCD_LEFT_X          1
    #define LCD_LEFT_Y          2
#elif ST7735_IS_160X80
    #define LCD_WIDTH           160
    #define LCD_HEIGHT          80
    #define LCD_GRAMWIDTH       160
    #define LCD_GRAMHEIGH       80
    #define LCD_NORM_X          2
    #define LCD_NORM_Y          1
    #define LCD_RIGHT_X         3
    #define LCD_RIGHT_Y         2
    #define LCD_UPSIDE_X        2
    #define LCD_UPSIDE_Y        3
    #define LCD_LEFT_X          1
    #define LCD_LEFT_Y          2
#endif


extern uint8_t ScrWidth;       // ширина и высота экрана
extern uint8_t ScrHeight;
extern uint8_t granHeight;
extern lcd_orientation_t orientation;


void lcd_Init(void);

static __inline uint8_t lcd_GetScreenWidth(void) { return ScrWidth; }
static __inline uint8_t lcd_GetScreenHeight(void) { return ScrHeight; }
static __inline uint8_t lcd_GetGranHeight(void) { return granHeight; }
static __inline lcd_orientation_t lcd_GetOrientation(void) { return orientation; }

void lcd_SetScrollArea(uint16_t tfa, uint16_t bfa);
void lcd_SetScrollStart(uint16_t line);

void lcd_SetOrientation(lcd_orientation_t m);
void lcd_ColorSpace(colorspace_t cspace);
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


void lcd_DrawDataStart(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void lcd_DrawDataFinish(void);
void lcd_DrawDataNextW(uint16_t d);
