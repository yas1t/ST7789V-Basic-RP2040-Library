
#include "st7789.hpp"

#define SCLK 18
#define MOSI 19
#define RST  27
#define DC   26
#define CS   22

int main() {
    ST7789:ST7789::disp_pins
        display_pins = {18, 19, 27, 26, 22};

    ST7789::display lcd(spi0, &display_pins, 20);


    uint16_t col = 0xF100;
    while(true) {
        lcd.clear(col);

        for(int i = 0; i < 100; i++) {
            lcd.draw_pixel(100, i, 0xffff);
        }

        lcd.flush();
    }

    return 0;
}
