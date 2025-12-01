#pragma once
#include <LovyanGFX.hpp>

class DisplayDriver {
 public:
  bool begin();
  lgfx::LGFX_Device& tft();

 private:
  class LGFX : public lgfx::LGFX_Device {
   public:
    LGFX();

   private:
    lgfx::Bus_SPI _bus_instance;
    lgfx::Panel_ST7789 _panel_instance;
    lgfx::Light_PWM _light_instance;
  };

  LGFX _tft;
};

