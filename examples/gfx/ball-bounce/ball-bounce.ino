#define LCD_MAX_RESOLUTION (16*2)
#include <Lcd2004gfx.h>

Lcd2004gfx lcd(12, 11, 20, 9, 8, 7, 6, 5, 4, 3, 16, 2);

int16_t x = 1;
int8_t dx = 1;

void setup()
{
    lcd.init();
    lcd.clear();
    lcd.update();
}

void loop()
{
    lcd.clear();

    lcd.circle(x, lcd.height() / 2, 1, GFX_FILL);

    lcd.update();

    x += dx;
    if (x <= 1 || x >= lcd.width() - 2)
        dx = -dx;

    delay(80);
}
