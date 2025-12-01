#include "display.h"

using lgfx::v1::gpio_num_t;

namespace {
constexpr int TFT_SPI_HOST = SPI2_HOST;
constexpr gpio_num_t PIN_LCD_MOSI = GPIO_NUM_11;
constexpr gpio_num_t PIN_LCD_MISO = GPIO_NUM_NC;
constexpr gpio_num_t PIN_LCD_SCLK = GPIO_NUM_12;
constexpr gpio_num_t PIN_LCD_CS = GPIO_NUM_10;
constexpr gpio_num_t PIN_LCD_DC = GPIO_NUM_13;
constexpr gpio_num_t PIN_LCD_RST = GPIO_NUM_14;
constexpr gpio_num_t PIN_LCD_BL = GPIO_NUM_38;
constexpr int PANEL_WIDTH = 170;
constexpr int PANEL_HEIGHT = 320;
constexpr int OFFSET_X = 35;
constexpr int OFFSET_Y = 0;
}

DisplayDriver::LGFX::LGFX() {
  {  // SPI bus config
    auto cfg = _bus_instance.config();
    cfg.spi_host = TFT_SPI_HOST;
    cfg.spi_mode = 0;
    cfg.freq_write = 80000000;
    cfg.freq_read = 16000000;
    cfg.spi_3wire = false;
    cfg.use_lock = true;
    cfg.dma_channel = SPI_DMA_CH_AUTO;
    cfg.pin_sclk = PIN_LCD_SCLK;
    cfg.pin_mosi = PIN_LCD_MOSI;
    cfg.pin_miso = PIN_LCD_MISO;
    cfg.pin_dc = PIN_LCD_DC;
    _bus_instance.config(cfg);
    _panel_instance.setBus(&_bus_instance);
  }

  {  // panel config
    auto cfg = _panel_instance.config();
    cfg.pin_cs = PIN_LCD_CS;
    cfg.pin_rst = PIN_LCD_RST;
    cfg.pin_busy = -1;

    cfg.panel_width = PANEL_WIDTH;
    cfg.panel_height = PANEL_HEIGHT;
    cfg.offset_x = OFFSET_X;
    cfg.offset_y = OFFSET_Y;
    cfg.offset_rotation = 0;
    cfg.dummy_read_pixel = 8;
    cfg.dummy_read_bits = 1;
    cfg.readable = false;
    cfg.invert = true;
    cfg.rgb_order = false;
    cfg.dlen_16bit = false;
    cfg.bus_shared = true;
    _panel_instance.config(cfg);
  }

  {  // backlight config
    auto cfg = _light_instance.config();
    cfg.pin_bl = PIN_LCD_BL;
    cfg.invert = false;
    cfg.freq = 12000;
    cfg.pwm_channel = 7;
    _light_instance.config(cfg);
    _panel_instance.setLight(&_light_instance);
  }

  setPanel(&_panel_instance);
}

bool DisplayDriver::begin() { return _tft.begin(); }

lgfx::LGFX_Device& DisplayDriver::tft() { return _tft; }

