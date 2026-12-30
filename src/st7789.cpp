#include "st7789.hpp"

#include "st7789_commands.hpp"
#include <hardware/spi.h>

namespace ST7789 {

void display::write_cmd(uint8_t cmd) {
    gpio_put(pins.DC, LOW);
    gpio_put(pins.CS, LOW);

    spi_write_blocking(spi, &cmd, 1);
    gpio_put(pins.CS, HIGH);
}
void display::write_data(uint8_t data) {
    gpio_put(pins.DC, HIGH);
    gpio_put(pins.CS, LOW);

    spi_write_blocking(spi, &data, sizeof(data));
    gpio_put(pins.CS, HIGH);
}
void display::init(void) {
    spi_init(spi, (mhz * 1000000));
    gpio_set_function(pins.MOSI, GPIO_FUNC_SPI);
    gpio_set_function(pins.SCLK, GPIO_FUNC_SPI);

    gpio_init(pins.CS);
    gpio_set_dir(pins.CS, GPIO_OUT);

    gpio_init(pins.DC);
    gpio_set_dir(pins.DC, GPIO_OUT);

    gpio_init(pins.RST);
    gpio_set_dir(pins.RST, GPIO_OUT);
}
display::display(spi_inst_t *spi_used, disp_pins *p, uint8_t SCLK_speed) {
    pins = *p;
    spi = spi_used;
    mhz = SCLK_speed;

    SET_BITMODE(8);

    init();
    hard_rst();
    sleep_ms(120);

    write_cmd(ST7789_CMD_SWRESET);
    sleep_ms(120);

    write_cmd(ST7789_CMD_SLPOUT);
    sleep_ms(120);

    write_cmd(ST7789_CMD_COLMOD);
    write_data(0x55);

    write_cmd(ST7789_CMD_MADCTL);
    write_data(0x08);

    write_cmd(ST7789_CMD_INVOFF);
    write_cmd(ST7789_CMD_NORON);
    write_cmd(ST7789_CMD_DISPON);
}
void display::hard_rst(void) {
    gpio_put(pins.RST, HIGH);
    sleep_ms(10);

    gpio_put(pins.RST, LOW);
    sleep_ms(10);

    gpio_put(pins.RST, HIGH);
}

void display::flush(void) {
    // column
    write_cmd(ST7789_CMD_CASET);

    write_data(0);
    write_data(0);
    write_data((WIDTH-1) >> 8);
    write_data(WIDTH-1 & 0xFF);

    // row
    write_cmd(ST7789_CMD_RASET);

    write_data(0 >> 8);
    write_data(0 & 0xFF);
    write_data((HEIGHT-1) >> 8);
    write_data(HEIGHT-1 & 0xFF);

    // write to ram
    write_cmd(ST7789_CMD_RAMWR);

    gpio_put(pins.DC, HIGH);
    gpio_put(pins.CS, LOW);


    SET_BITMODE(16);
    spi_write16_blocking(spi, frame_buffer, WIDTH*HEIGHT);
    SET_BITMODE(8);

    gpio_put(pins.CS, HIGH);
}

void display::clear(uint16_t col) {
    for(int i = 0; i < WIDTH*HEIGHT; i++) {
        frame_buffer[i] = col;
    }
}


void display::draw_pixel(uint16_t x, uint16_t y, uint16_t col) {
    frame_buffer[WIDTH * y + x] = col;
}


}
