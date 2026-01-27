#include "stm32f1xx.h"
#include "stm32f103xb.h"
#include <stdint.h>
#include "st7735.h"
#include "../timebase.h"

/****************************/

#define CMD_DELAY_MS 0x80
#define CMD_END      0xFF

/****************************/

#define ST7735_NOP     0x00
#define ST7735_SWRESET 0x01
#define ST7735_RDDID   0x04
#define ST7735_RDDST   0x09

#define ST7735_SLPIN   0x10
#define ST7735_SLPOUT  0x11
#define ST7735_PTLON   0x12
#define ST7735_NORON   0x13

#define ST7735_INVOFF  0x20
#define ST7735_INVON   0x21
#define ST7735_DISPOFF 0x28
#define ST7735_DISPON  0x29
#define ST7735_CASET   0x2A
#define ST7735_RASET   0x2B
#define ST7735_RAMWR   0x2C
#define ST7735_RAMRD   0x2E

#define ST7735_PTLAR   0x30
#define ST7735_VSCLDEF 0x33     // Vertical Scroll Definition
#define ST7735_COLMOD  0x3A
#define ST7735_MADCTL  0x36
#define ST7735_VSCSAD  0x37

#define ST7735_FRMCTR1 0xB1
#define ST7735_FRMCTR2 0xB2
#define ST7735_FRMCTR3 0xB3
#define ST7735_INVCTR  0xB4
#define ST7735_DISSET5 0xB6

#define ST7735_PWCTR1  0xC0
#define ST7735_PWCTR2  0xC1
#define ST7735_PWCTR3  0xC2
#define ST7735_PWCTR4  0xC3
#define ST7735_PWCTR5  0xC4
#define ST7735_VMCTR1  0xC5

#define ST7735_RDID1   0xDA
#define ST7735_RDID2   0xDB
#define ST7735_RDID3   0xDC
#define ST7735_RDID4   0xDD

#define ST7735_PWCTR6  0xFC

#define ST7735_GMCTRP1 0xE0
#define ST7735_GMCTRN1 0xE1


lcd_orientation_t orientation;       // ориентация экрана
uint8_t MadctrlData;
uint8_t ScrWidth;                   // ширина и высота экрана
uint8_t ScrHeight;
colorspace_t ColSpace;
uint8_t sleep;
uint8_t deltaX, deltaY; // смещение координат для некоторых дисплеев
uint8_t granHeight;


// based on Adafruit ST7735 library for Arduino
static const uint8_t
  init_cmds[] = {            // Init for 7735R, part 1 (red or green tab)
    ST7735_SWRESET,   CMD_DELAY_MS,  //  1: Software reset, 0 args, w/delay
      150,                    //     150 ms delay
    ST7735_SLPOUT ,   CMD_DELAY_MS,  //  2: Out of sleep mode, 0 args, w/delay
      255,                    //     500 ms delay
    ST7735_FRMCTR1, 3      ,  //  3: Frame rate ctrl - normal mode, 3 args:
      0x01, 0x2C, 0x2D,       //     Rate = fosc/(1x2+40) * (LINE+2C+2D)
    ST7735_FRMCTR2, 3      ,  //  4: Frame rate control - idle mode, 3 args:
      0x01, 0x2C, 0x2D,       //     Rate = fosc/(1x2+40) * (LINE+2C+2D)
    ST7735_FRMCTR3, 6      ,  //  5: Frame rate ctrl - partial mode, 6 args:
      0x01, 0x2C, 0x2D,       //     Dot inversion mode
      0x01, 0x2C, 0x2D,       //     Line inversion mode
    ST7735_INVCTR , 1      ,  //  6: Display inversion ctrl, 1 arg, no delay:
      0x07,                   //     No inversion
    ST7735_PWCTR1 , 3      ,  //  7: Power control, 3 args, no delay:
      0xA2,
      0x02,                   //     -4.6V
      0x84,                   //     AUTO mode
    ST7735_PWCTR2 , 1      ,  //  8: Power control, 1 arg, no delay:
      0xC5,                   //     VGH25 = 2.4C VGSEL = -10 VGH = 3 * AVDD
    ST7735_PWCTR3 , 2      ,  //  9: Power control, 2 args, no delay:
      0x0A,                   //     Opamp current small
      0x00,                   //     Boost frequency
    ST7735_PWCTR4 , 2      ,  // 10: Power control, 2 args, no delay:
      0x8A,                   //     BCLK/2, Opamp current small & Medium low
      0x2A,
    ST7735_PWCTR5 , 2      ,  // 11: Power control, 2 args, no delay:
      0x8A, 0xEE,
    ST7735_VMCTR1 , 1      ,  // 12: Power control, 1 arg, no delay:
      0x0E,
    ST7735_INVOFF , 0      ,  // 13: Don't invert display, no args, no delay
    ST7735_MADCTL , 1      ,  // 14: Memory access control (directions), 1 arg:
        8,                    //     row addr/col addr, bottom to top refresh
    ST7735_COLMOD , 1      ,  // 15: set color mode, 1 arg, no delay:
      0x05,                   //     16-bit color

#if (defined(ST7735_IS_128X128) || defined(ST7735_IS_160X128))
    ST7735_CASET  , 4      ,  //  1: Column addr set, 4 args, no delay:
      0x00, 0x00,             //     XSTART = 0
      0x00, 0x7F,             //     XEND = 127
    ST7735_RASET  , 4      ,  //  2: Row addr set, 4 args, no delay:
      0x00, 0x00,             //     XSTART = 0
      0x00, 0x7F,             //     XEND = 127
//      0x00, 0x9F },           //     XEND = 127
#endif // ST7735_IS_128X128

#ifdef ST7735_IS_160X80
    ST7735_CASET  , 4      ,  //  1: Column addr set, 4 args, no delay:
      0x00, 0x00,             //     XSTART = 0
      0x00, 0x4F,             //     XEND = 79
    ST7735_RASET  , 4      ,  //  2: Row addr set, 4 args, no delay:
      0x00, 0x00,             //     XSTART = 0
      0x00, 0x9F ,            //     XEND = 159
    ST7735_INVON, 0 ,         //  3: Invert colors
#endif

    ST7735_GMCTRP1, 16      , //  1: Magical unicorn dust, 16 args, no delay:
      0x02, 0x1c, 0x07, 0x12,
      0x37, 0x32, 0x29, 0x2d,
      0x29, 0x25, 0x2B, 0x39,
      0x00, 0x01, 0x03, 0x10,
    ST7735_GMCTRN1, 16      , //  2: Sparkles and rainbows, 16 args, no delay:
      0x03, 0x1d, 0x07, 0x06,
      0x2E, 0x2C, 0x29, 0x2D,
      0x2E, 0x2E, 0x37, 0x3F,
      0x00, 0x00, 0x02, 0x10,
    ST7735_NORON  ,    CMD_DELAY_MS, //  3: Normal display on, no args, w/delay
      10,                     //     10 ms delay
    ST7735_DISPON ,    CMD_DELAY_MS, //  4: Main screen turn on, no args w/delay
      100,                  //     100 ms delay
    CMD_END
  };


// выбор дисплея на линии
#define lcd_Select()        (GPIO_RESET(ST7735_CS_PORT, ST7735_CS_PIN))
#define lcd_UnSelect()      (GPIO_SET(ST7735_CS_PORT, ST7735_CS_PIN))

// переключение дисплея на режим приема команд/данных
#define lcd_CmdMode()       (GPIO_RESET(ST7735_A0_PORT, ST7735_A0_PIN))
#define lcd_DataMode()      (GPIO_SET(ST7735_A0_PORT,ST7735_A0_PIN))


void lcd_Reset()
{
    lcd_Select();
    GPIO_RESET(ST7735_RST_PORT, ST7735_RST_PIN);
    bsp_delay_ms(5);
    GPIO_SET(ST7735_RST_PORT, ST7735_RST_PIN);
    lcd_UnSelect();
}

static inline void spi_write_command(uint8_t data)
{
    while (!(SPI_PORT->SR & SPI_SR_TXE)) {}
    *(volatile uint8_t *)&SPI_PORT->DR = data;
    // RXNE нужен только для обычного SPI, не для однонаправленного!
    // while (!(SPI_PORT->SR & SPI_SR_RXNE)) {}
    // (void)SPI_PORT->DR;

    // ждем завершения отправки
    while (SPI_PORT->SR & SPI_SR_BSY) {}
}

static inline void spi_write_data(uint8_t data)
{
    // ждем свободного буфера передатчика
    while (!(SPI_PORT->SR & SPI_SR_TXE)) {}
    *(volatile uint8_t *)&SPI_PORT->DR = data;
}

void spi_flush(void)
{
    while (SPI_PORT->SR & SPI_SR_BSY) {}
}


void lcd_command(uint8_t cmd)
{
    lcd_CmdMode();
    lcd_Select();
    spi_write_command(cmd);
    lcd_UnSelect();
}

void lcd_data(uint8_t data)
{
    lcd_DataMode();
    lcd_Select();
    spi_write_data(data);
    spi_flush();
    lcd_UnSelect();
}

void lcd_data_w(uint16_t data)
{
    lcd_DataMode();
    lcd_Select();
    spi_write_data(data >> 8);
    spi_write_data(data & 0xFF);
    spi_flush();
    lcd_UnSelect();
}

void lcd_data_array(uint8_t *data, uint16_t size)
{
    lcd_DataMode();
    lcd_Select();
    while (size)
    {
        spi_write_data(*data);
        data++;
        size--;
    }
    spi_flush();
    lcd_UnSelect();
}


void lcd_InitDisplay(const uint8_t *addr)
{
    uint8_t numArgs;
    uint16_t ms;

    lcd_Reset();

    while (*addr != CMD_END)
    {
        uint8_t cmd = *addr++;
        lcd_command(cmd);

        numArgs = *addr++;
        // If high bit set, delay follows args
        ms = numArgs & CMD_DELAY_MS;
        numArgs &= ~CMD_DELAY_MS;
        if(numArgs) {
            lcd_data_array((uint8_t*)addr, numArgs);
            addr += numArgs;
        }

        if(ms) {
            ms = *addr++;
            if (ms == 255)
                ms = 500;
            bsp_delay_ms(ms);
        }
    }
}


void lcd_InitSPI()
{
#if SPI_PORT_LCD == 1
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN | RCC_APB2ENR_IOPAEN;
#elif SPI_PORT_LCD == 2
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
#elif _SPI_PORT == 3
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN | RCC_APB2ENR_AFIOEN;
    RCC->APB1ENR |= RCC_APB1ENR_SPI3EN;
    /* Disable JTAG, free PB3 */
    AFIO->MAPR |= AFIO_MAPR_SWJ_CFG_JTAGDISABLE;
#endif

    // Настраиваем пины
    gpio_config(SPI_GPIO_PORT, SPI_SCK_PIN, GPIO_AF_PP_50MHz);
    gpio_config(SPI_GPIO_PORT, SPI_MOSI_PIN, GPIO_AF_PP_50MHz);
    gpio_config(ST7735_CS_PORT,  ST7735_CS_PIN, GPIO_OUT_PP_50MHz);
    gpio_config(ST7735_RST_PORT, ST7735_RST_PIN, GPIO_OUT_PP_50MHz);
    gpio_config(ST7735_A0_PORT,  ST7735_A0_PIN, GPIO_OUT_PP_50MHz);

    // Отключаем SPI на время настройки
    SPI_PORT->CR1 = 0;
    SPI_PORT->CR2 = 0;

    // Настраиваем
    SPI_PORT->CR1 =
          SPI_CR1_MSTR              // Master mode
        | SPI_CR1_BR_0              // Baudrate = fPCLK / 2
        | SPI_CR1_SSM               // Software NSS
        | SPI_CR1_SSI;              // NSS = 1

    // 1-line TX mode, MISO unu
    SPI_PORT->CR1 |= SPI_CR1_BIDIMODE | SPI_CR1_BIDIOE;
    // Enable SPI
    SPI_PORT->CR1 |= SPI_CR1_SPE;
}


void lcd_Init()
{
    ColSpace = COLORSPACE_RGB;
    sleep = 0;

    lcd_InitSPI();
    lcd_InitDisplay(init_cmds);

    lcd_SetOrientation(LCD_PORTRAIT);
    lcd_SetScrollArea(0, 0);
    lcd_command(ST7735_RAMWR);
}


void lcd_SetScrollArea(uint16_t tfa, uint16_t bfa)
{
    int16_t vsa;

    vsa = LCD_GRAMHEIGH - tfa - bfa;
    if (vsa >= 0)
    {
        lcd_command(ST7735_VSCLDEF);
        lcd_data_w(tfa);
        lcd_data_w(vsa);
        lcd_data_w(bfa);
    }
}


void lcd_SetScrollStart(uint16_t line) {
    line %= granHeight;

    lcd_command(ST7735_VSCSAD);
    lcd_data_w(line);
}


void lcd_SetOrientation(lcd_orientation_t m)
{
    orientation = m > LCD_LANDSCAPE_RIGHT ? LCD_PORTRAIT : m;

    switch (orientation)
    {
        case LCD_PORTRAIT:
        default:
            MadctrlData = 0b00001000; // normal
            ScrWidth  = LCD_WIDTH;
            ScrHeight = LCD_HEIGHT;   //-__OFFSET;
            granHeight = LCD_GRAMHEIGH;
            deltaX = LCD_NORM_X;
            deltaY = LCD_NORM_Y;
            break;
        case LCD_LANDSCAPE_LEFT:
            MadctrlData = 0b01101000; // XY exchange
            ScrWidth  = LCD_HEIGHT;   //-__OFFSET;
            ScrHeight = LCD_WIDTH;
            granHeight = LCD_GRAMWIDTH;
            deltaX = LCD_LEFT_X;
            deltaY = LCD_LEFT_Y;
            break;
        case LCD_PORTRAIT_INVERTED:
            MadctrlData = 0b11001000; // X-Y-Mirror
            ScrWidth  = LCD_WIDTH;
            ScrHeight = LCD_HEIGHT;   //-__OFFSET;
            granHeight = LCD_GRAMHEIGH;
            deltaX = LCD_UPSIDE_X;
            deltaY = LCD_UPSIDE_Y;
            break;
        case LCD_LANDSCAPE_RIGHT:
            MadctrlData = 0b10101000; // X-Y Exchange, Y-Mirror
            ScrWidth  = LCD_HEIGHT;
            ScrHeight = LCD_WIDTH;   //-__OFFSET;
            granHeight = LCD_GRAMWIDTH;
            deltaX = LCD_RIGHT_X;
            deltaY = LCD_RIGHT_Y;
            break;
    }
    lcd_ColorSpace(ColSpace);
    lcd_command(ST7735_MADCTL);
    lcd_data(MadctrlData);
}


void lcd_ColorSpace(colorspace_t cspace)
{
    if (cspace == COLORSPACE_GBR)
    {
        MadctrlData |= (1 << 3);    // COLORSPACE_GBR
        ColSpace = COLORSPACE_GBR;
    } else {
        MadctrlData &= ~(1 << 3);
        ColSpace = COLORSPACE_RGB;
    }
}

void lcd_SleepMode(char mode)
{
    if (mode)
    {
        if (sleep == 1)
            return;                 //already sleeping
        sleep = 1;
        lcd_command(ST7735_SLPIN);
        bsp_delay_ms(5);                //needed
    } else {
        if (sleep == 0)
            return;                 //Already awake
        sleep = 0;
        lcd_command(ST7735_SLPOUT);
        bsp_delay_ms(120);              //needed
    }
}

uint16_t lcd_rgb2col(uint8_t r, uint8_t g, uint8_t b)
{
    uint16_t cr, cg, cb;

    cr = ((uint16_t)(r & 0xF8)) << 8;
    cg = ((uint16_t)(g & 0xFC)) << 3;
    cb = ((uint16_t)(b & 0xF8)) >> 3;
    return (cr | cg | cb);             //rrrrrggg gggbbbbb
}

void lcd_col2rgb(uint16_t col, uint8_t *r, uint8_t *g, uint8_t *b)
{
    // rrrrrggg gggbbbbb
    *r = (col >> 8) & 0xF8;
    *g = ((col >> 3) & 0xFC);
    *b = (col << 3) & 0xF8;
}

void lcd_InvertColors(char invert)
{
    lcd_command(invert ? ST7735_INVON : ST7735_INVOFF);
}

void lcd_SetAddrWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1)
{
    // column address set
    lcd_command(ST7735_CASET);
    lcd_data_w(x0 + deltaX);
    lcd_data_w(x1 + deltaX);
    lcd_command(ST7735_RASET);
    lcd_data_w(y0 + deltaY);
    lcd_data_w(y1 + deltaY);
    // write to RAM
    lcd_command(ST7735_RAMWR);
}



void lcd_DrawDataStart(uint8_t x, uint8_t y, uint8_t w, uint8_t h)
{
    lcd_SetAddrWindow(x, y, x+w-1, y+h-1);
    lcd_DataMode();
    lcd_Select();
}

void lcd_DrawDataFinish(void)
{
    spi_flush();
    lcd_UnSelect();
}

void lcd_DrawDataNextW(uint16_t d)
{
    spi_write_data(d >> 8);
    spi_write_data(d & 0xFF);
}



/*
+----------------------------------------------------------------------------+
|                                                                            |
|                            GRAPHIC PRIMITIVES                              |
|                                                                            |
+----------------------------------------------------------------------------+
*/


char boundaryCheck(uint16_t x, uint16_t y)
{
    if ((x >= ScrWidth) || (y >= ScrHeight))
        return -1;
    return 0;
}


void lcd_Pixel(uint8_t x, uint8_t y, uint16_t color)
{
    if (boundaryCheck(x,y))
        return;
    lcd_SetAddrWindow(x, y, x, y);
    lcd_data_w(color);
}


void lcd_FillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color)
{
    uint16_t size;

    if (boundaryCheck(x,y))
        return;
    if ((x + w - 1) >= ScrWidth)
        w = ScrWidth  - x;
    if ((y + h - 1) >= ScrHeight)
        h = ScrHeight - y;
    lcd_DrawDataStart(x, y, w, h);
    size = (uint16_t) w * (uint16_t) h;
    while (size)
    {
        lcd_DrawDataNextW(color);
        size--;
    }
    lcd_DrawDataFinish();
}


void lcd_FillScreen(uint16_t color)
{
    uint16_t px;

    lcd_DrawDataStart(0x00, 0x00, ScrWidth, ScrHeight);
    for (px = 0; px < ScrWidth * ScrHeight; px++)
    {
        lcd_DrawDataNextW(color);
    }
    lcd_DrawDataFinish();
}


void lcd_DrawBitmap(uint8_t x, uint8_t y, const uint16_t* bmp)
{
    uint16_t w, h, size;
    const uint16_t *p = bmp;

    w = *p++;
    h = *p++;
    size = w * h;
    lcd_DrawDataStart(x, y, w, h);
    while (size)
    {
        lcd_DrawDataNextW(*p);
        p++;
        size--;
    }
    lcd_DrawDataFinish();
}


void lcd_Line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color)
{
    int16_t dX;
    int16_t dY;
    int16_t dXsym;
    int16_t dYsym;
    int16_t dx1;
    int16_t dy1;
    int16_t di;

    dX = x1-x0;
    dY = y1-y0;
    dXsym = (dX > 0) ? 1 : -1;
    dYsym = (dY > 0) ? 1 : -1;

    dX *= dXsym;
    dY *= dYsym;
    dx1 = dX << 1;
    dy1 = dY << 1;

    if (dX >= dY)
    {
        di = dy1 - dX;
        while (x0 != x1)
        {
            lcd_Pixel(x0, y0, color);
            x0 += dXsym;
            if (di < 0)
            {
                di += dy1;
            } else {
                di += dy1 - dx1;
                y0 += dYsym;
            }
        }
    } else {
        di = dx1 - dY;
        while (y0 != y1)
        {
            lcd_Pixel(x0, y0, color);
            y0 += dYsym;
            if (di < 0)
            {
                di += dx1;
            } else {
                di += dx1 - dy1;
                x0 += dXsym;
            }
        }
    }
    lcd_Pixel(x0, y0, color);
}



void lcd_VLine(uint8_t x, uint8_t y, uint8_t len, uint16_t color)
{
    if (boundaryCheck(x,y))
        return;

    if ((y+len-1) >= ScrHeight)
        len = ScrHeight-y;
    lcd_DrawDataStart(x, y, 1, len);
    while (len--)
    {
        lcd_DrawDataNextW(color);
    }
    lcd_DrawDataFinish();
}

void lcd_HLine(uint8_t x, uint8_t y, uint8_t len, uint16_t color)
{
    if (boundaryCheck(x,y))
        return;

    if ((x+len-1) >= ScrWidth)
        len = ScrWidth - x;

    lcd_DrawDataStart(x, y, len, 1);
    while (len--)
    {
        lcd_DrawDataNextW(color);
    }
    lcd_DrawDataFinish();
}

void lcd_FillCircle(uint8_t x, uint8_t y, uint8_t radius, uint16_t color)
{
    int8_t f;
    int8_t ddF_x, ddF_y;
    int8_t xt, yt;

    if (boundaryCheck(x,y))
        return;

    f = 1 - radius;
    ddF_x = 1;
    ddF_y = -2 * radius;
    xt = 0;
    yt = radius;
    lcd_VLine(x, y-radius, radius + radius, color);
    while (xt < yt)
    {
        if (f >= 0)
        {
            yt--;
            ddF_y += 2;
            f += ddF_y;
        }
        xt++;
        ddF_x += 2;
        f += ddF_x;
        lcd_VLine(x-xt, y-yt, yt + yt, color);
        lcd_VLine(x+xt, y-yt, yt + yt, color);
        lcd_VLine(x-yt, y-xt, xt + xt, color);
        lcd_VLine(x+yt, y-xt, xt + xt, color);
    }
}


void lcd_Circle(uint8_t x, uint8_t y, uint8_t radius, uint16_t color)
{
    int8_t ddF_x, ddF_y;
    int8_t xt, yt;
    int8_t f;

    if (boundaryCheck(x,y))
        return;

    lcd_Pixel(x, y+radius, color);
    lcd_Pixel(x, y-radius, color);
    lcd_Pixel(x+radius, y, color);
    lcd_Pixel(x-radius, y, color);

    xt = 0;
    yt = radius;
    f = 1 - radius;
    ddF_x = 1;
    ddF_y = -2 * radius;
    while (xt < yt)
    {
        if (f >= 0)
        {
            yt--;
            ddF_y += 2;
            f += ddF_y;
        }
        xt++;
        ddF_x += 2;
        f += ddF_x;

        lcd_Pixel(x + xt, y + yt, color);
        lcd_Pixel(x - xt, y + yt, color);
        lcd_Pixel(x + xt, y - yt, color);
        lcd_Pixel(x - xt, y - yt, color);

        lcd_Pixel(x + yt, y + xt, color);
        lcd_Pixel(x - yt, y + xt, color);
        lcd_Pixel(x + yt, y - xt, color);
        lcd_Pixel(x - yt, y - xt, color);
    }
}


void lcd_Rect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint16_t color)
{
    lcd_HLine(x, y,   w, color);
    lcd_HLine(x, y+h-1, w, color);
    lcd_VLine(x, y, h, color);
    lcd_VLine(x+w-1, y, h, color);
}


void lcd_RectThick(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t tx, uint8_t ty, uint16_t color)
{
    lcd_FillRect(x, y, w, ty, color);
    lcd_FillRect(x, y+h-ty, w, ty, color);
    lcd_FillRect(x, y+ty, tx, h-ty-ty, color);
    lcd_FillRect(x+w-tx, y+ty, tx, h-ty-ty, color);
}
