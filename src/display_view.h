#pragma once
#include <LovyanGFX.hpp>

#include "bms_data.h"
#include "display.h"

class DisplayView {
 public:
  explicit DisplayView(DisplayDriver& driver);
  void render(const BmsData& data, uint32_t nowMs);

 private:
  void drawHeader();
  void drawPackInfo(const BmsData& data, int16_t y);
  void drawTemperatureInfo(const BmsData& data, int16_t y);
  void drawCellInfo(const BmsData& data, int16_t y);
  void drawBar(int16_t x, int16_t y, int16_t w, int16_t h, float ratio,
               uint16_t color);

  DisplayDriver& driver_;
  lgfx::LGFX_Device& tft_;
};

