#include "stm32f1xx.h"

#include "fonts.h"

#include ".\fonts\8x12.h"
//#include "fonts/13x20.h"
//#include "fonts/31x47.h"

#include "text.h"


void selectFont(uint8_t font)
{
    switch (font)
    {
        case FONT_8x12:
                setFont(Fnt8x12, 8, 12, 32, 0xff, BITSTD);
                break;
/*
        case FONT_13x20:
                setFont(Times_New_Roman13x20, 13, 20, 45, 60, MIKRO);
                break;
        case FONT_31x47:
                setFont(Times_New_Roman31x47, 31, 47, 45, 57, MIKRO);
                break;
*/
        default:
                setFont(Fnt8x12, 8, 12, 32, 0xff, BITSTD);
                break;
    }
}
