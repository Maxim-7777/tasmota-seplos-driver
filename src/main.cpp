#include <Arduino.h>
#include <cmath>

#include "bms_data.h"
#include "display.h"
#include "display_view.h"

namespace {
constexpr uint32_t DISPLAY_REFRESH_MS = 750;
constexpr uint32_t BMS_POLL_MS = 250;
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr int BMS_UART_NUM = 1;
constexpr int BMS_UART_RX_PIN = 17;
constexpr int BMS_UART_TX_PIN = 18;
}  // namespace

HardwareSerial BmsSerial(BMS_UART_NUM);

DisplayDriver displayDriver;
DisplayView* displayView;
BmsData latestData;

void initBmsUart() {
  BmsSerial.begin(SERIAL_BAUD, SERIAL_8N1, BMS_UART_RX_PIN, BMS_UART_TX_PIN);
}

void mockUpdateFromBms() {
  static float angle = 0.0f;
  angle += 0.05f;
  latestData.packVoltage = 350.0f + 10.0f * sinf(angle);
  latestData.packCurrent = 10.0f * cosf(angle * 0.7f);
  latestData.stateOfCharge = 50.0f + 30.0f * sinf(angle * 0.4f);
  latestData.cells.minVoltage = 3.45f + 0.01f * sinf(angle);
  latestData.cells.maxVoltage = 3.55f + 0.01f * cosf(angle);
  latestData.cells.minCell = 1;
  latestData.cells.maxCell = 12;
  latestData.temps.minTemp = 22.0f + 4.0f * sinf(angle * 0.5f);
  latestData.temps.maxTemp = 30.0f + 5.0f * cosf(angle * 0.6f);
  latestData.lastUpdateMs = millis();
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  initBmsUart();

  if (!displayDriver.begin()) {
    Serial.println("Display init failed");
  }
  static DisplayView view(displayDriver);
  displayView = &view;
}

void loop() {
  static uint32_t lastPoll = 0;
  static uint32_t lastRender = 0;
  const uint32_t now = millis();

  if (now - lastPoll >= BMS_POLL_MS) {
    lastPoll = now;
    mockUpdateFromBms();
  }

  if (displayView && now - lastRender >= DISPLAY_REFRESH_MS) {
    lastRender = now;
    displayView->render(latestData, now);
  }
}

