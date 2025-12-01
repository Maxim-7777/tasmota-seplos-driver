#pragma once
#include <Arduino.h>

struct CellStats {
  float minVoltage = 0.0f;
  float maxVoltage = 0.0f;
  uint8_t minCell = 0;
  uint8_t maxCell = 0;
};

struct TemperatureStats {
  float minTemp = 0.0f;
  float maxTemp = 0.0f;
};

struct BmsData {
  float packVoltage = 0.0f;
  float packCurrent = 0.0f;
  float stateOfCharge = 0.0f;
  CellStats cells;
  TemperatureStats temps;
  unsigned long lastUpdateMs = 0;
};
