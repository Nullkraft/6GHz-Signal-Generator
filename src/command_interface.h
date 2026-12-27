#pragma once

#include <Arduino.h>
#include <stdint.h>

constexpr uint8_t PIN_CLK_LO1 = A1;
constexpr uint8_t PIN_DAT_LO1 = A2;
constexpr uint8_t PIN_LE_LO1  = A3;
constexpr uint8_t PIN_RF_EN1  = 5;
constexpr uint8_t PIN_LOCK_DET1 = 3;

constexpr double MIN_RF_INPUT_MHZ = 23.5;
constexpr double MAX_RF_INPUT_MHZ = 6000.0;
constexpr size_t INPUT_BUFFER_SIZE = 96;

void printBanner();
void pollSerial();
