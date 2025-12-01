#include <algorithm>
#include "display_view.h"

namespace {
constexpr uint16_t COLOR_BG = lgfx::color565(0, 0, 0);
constexpr uint16_t COLOR_TEXT = lgfx::color565(240, 240, 240);
constexpr uint16_t COLOR_ACCENT = lgfx::color565(120, 200, 255);
constexpr uint16_t COLOR_WARN = lgfx::color565(255, 180, 60);
constexpr uint16_t COLOR_SOC = lgfx::color565(100, 220, 120);
}

DisplayView::DisplayView(DisplayDriver& driver)
    : driver_(driver), tft_(driver.tft()) {}

void DisplayView::render(const BmsData& data, uint32_t nowMs) {
  (void)nowMs;
  tft_.startWrite();
  tft_.fillScreen(COLOR_BG);
  drawHeader();
  int16_t y = 22;
  drawPackInfo(data, y);
  y += 70;
  drawTemperatureInfo(data, y);
  y += 60;
  drawCellInfo(data, y);
  tft_.endWrite();
}

void DisplayView::drawHeader() {
  tft_.setTextColor(COLOR_TEXT, COLOR_BG);
  tft_.setTextSize(1);
  tft_.setFont(&fonts::Font0);
  tft_.setCursor(8, 4);
  tft_.printf("TeslaBMS - T-Display-S3");
}

void DisplayView::drawPackInfo(const BmsData& data, int16_t y) {
  tft_.setTextColor(COLOR_ACCENT, COLOR_BG);
  tft_.setTextSize(2);
  tft_.setCursor(8, y);
  tft_.printf("V: %.2fV", data.packVoltage);
  tft_.setCursor(8, y + 22);
  tft_.printf("I: %.1fA", data.packCurrent);

  tft_.setTextSize(2);
  tft_.setTextColor(COLOR_TEXT, COLOR_BG);
  tft_.setCursor(8, y + 44);
  tft_.printf("SOC");

  const int16_t barX = 70;
  const int16_t barY = y + 48;
  const int16_t barW = 220;
  const int16_t barH = 14;
  drawBar(barX, barY, barW, barH, data.stateOfCharge / 100.0f, COLOR_SOC);
  tft_.setCursor(barX + barW + 6, barY - 4);
  tft_.setTextSize(1);
  tft_.setTextColor(COLOR_TEXT, COLOR_BG);
  tft_.printf("%3.0f%%", data.stateOfCharge);
}

void DisplayView::drawTemperatureInfo(const BmsData& data, int16_t y) {
  tft_.setTextColor(COLOR_ACCENT, COLOR_BG);
  tft_.setTextSize(2);
  tft_.setCursor(8, y);
  tft_.printf("Temp");

  tft_.setTextSize(2);
  tft_.setTextColor(COLOR_TEXT, COLOR_BG);
  tft_.setCursor(8, y + 22);
  tft_.printf("Min: %.1fC", data.temps.minTemp);
  tft_.setCursor(8, y + 44);
  tft_.printf("Max: %.1fC", data.temps.maxTemp);

  const float tempSpan = 80.0f;
  const float avgTemp = (data.temps.minTemp + data.temps.maxTemp) * 0.5f;
  drawBar(150, y + 10, 140, 12, avgTemp / tempSpan, COLOR_WARN);
}

void DisplayView::drawCellInfo(const BmsData& data, int16_t y) {
  tft_.setTextColor(COLOR_ACCENT, COLOR_BG);
  tft_.setTextSize(2);
  tft_.setCursor(8, y);
  tft_.printf("Cells");

  tft_.setTextSize(2);
  tft_.setTextColor(COLOR_TEXT, COLOR_BG);
  tft_.setCursor(8, y + 22);
  tft_.printf("Min: %.3fV (#%u)", data.cells.minVoltage, data.cells.minCell);
  tft_.setCursor(8, y + 44);
  tft_.printf("Max: %.3fV (#%u)", data.cells.maxVoltage, data.cells.maxCell);
}

void DisplayView::drawBar(int16_t x, int16_t y, int16_t w, int16_t h, float ratio,
                          uint16_t color) {
  const float clamped = std::max(0.0f, std::min(1.0f, ratio));
  const int16_t fillW = static_cast<int16_t>(w * clamped);
  tft_.drawRoundRect(x, y, w, h, 3, COLOR_TEXT);
  tft_.fillRoundRect(x + 2, y + 2, fillW > 4 ? fillW - 4 : 0, h - 4, 2,
                     color);
}

