#pragma once

#include <stdint.h>
#include <pico/stdlib.h>
#include <hardware/gpio.h>
#include <hardware/spi.h>

#define SET_BITMODE(x) spi_set_format(spi,x,SPI_CPOL_1,SPI_CPHA_1,SPI_MSB_FIRST)

#define WIDTH 240
#define HEIGHT 320

#define HIGH 1
#define LOW  0

namespace ST7789 {

typedef struct {
    uint8_t MOSI;
    uint8_t SCLK;
    uint8_t RST;
    uint8_t DC;
    uint8_t CS;
} disp_pins;

static uint16_t frame_buffer[WIDTH * HEIGHT];

class display {
private:
    spi_inst_t *spi;
    disp_pins pins;
    uint16_t mhz;

    void write_cmd(uint8_t cmd);
    void write_data(uint8_t data);
    void init(void);
public:
    display(spi_inst_t *spi_used, disp_pins *p, uint8_t SCLK_speed);
    void hard_rst(void);
    void clear(uint16_t col);
    void flush(void);
    void draw_pixel(uint16_t x, uint16_t y, uint16_t col);
};

}
