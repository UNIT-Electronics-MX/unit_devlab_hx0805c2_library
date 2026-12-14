// Pins of the QWIIC connector, taken from the board selected in Tools > Board.
// Defines SDA_PIN, SCL_PIN, RST_PIN (optional reset wire) and I2C_FREQ.
//
// Custom wiring: remove the #include of this file from the sketch and write
// your own values there:
//   constexpr int SDA_PIN = 8, SCL_PIN = 9, RST_PIN = 4;
//   constexpr uint32_t I2C_FREQ = 400000UL;
#pragma once

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pins, one entry per board. The comment is the GPIO number.
// RST_PIN is not part of the QWIIC connector: it is a separate, optional wire.
// ---------------------------------------------------------------------------

// ---- Pulsar ---------------------------------------------------------------

#if defined(ARDUINO_PULSAR_ESP32C6)
constexpr int SDA_PIN = SDA1;  // 6
constexpr int SCL_PIN = SCL1;  // 7
constexpr int RST_PIN = 4;

#elif defined(ARDUINO_PULSAR_ESP32C5)
constexpr int SDA_PIN = SDA_QWIIC;  // 1
constexpr int SCL_PIN = SCL_QWIIC;  // 6
constexpr int RST_PIN = 4;

#elif defined(ARDUINO_PULSAR_ESP32H2)
constexpr int SDA_PIN = SDA;  // 12
constexpr int SCL_PIN = SCL;  // 22
constexpr int RST_PIN = 4;

#elif defined(ARDUINO_UNIT_PULSAR_RP2350A)
constexpr int SDA_PIN = PIN_QWIIC_SDA;  // 24
constexpr int SCL_PIN = PIN_QWIIC_SCL;  // 25
constexpr int RST_PIN = 16;             // D3

// ---- DualMCU: two microcontrollers, each with its own connector -----------

#elif defined(ARDUINO_UNIT_DUALMCU_RP2040)
constexpr int SDA_PIN = PIN_WIRE1_SDA;  // 12
constexpr int SCL_PIN = PIN_WIRE1_SCL;  // 13
constexpr int RST_PIN = 16;

#elif defined(ARDUINO_UNIT_DUALMCU_ESP32)
constexpr int SDA_PIN = SDA;  // 21
constexpr int SCL_PIN = SCL;  // 22
constexpr int RST_PIN = 4;

// ---- DualMCU ONE: two microcontrollers, each with its own connector -------

#elif defined(ARDUINO_UNIT_DUALONE_RP2040)  // DualMCU ONE, RP2040 side (RP-JST)
// The UNIT core names this side "Dual ONE", without "MCU". It is the same board.
constexpr int SDA_PIN = 4;  // not the SDA/SCL header (20 / 21)
constexpr int SCL_PIN = 5;
constexpr int RST_PIN = 16;

#elif defined(ARDUINO_UNIT_DUALMCU_ONE_ESP32)  // DualMCU ONE, ESP32 side (ESP-JST)
constexpr int SDA_PIN = SDA;  // 21
constexpr int SCL_PIN = SCL;  // 22
constexpr int RST_PIN = 4;

// ---- Touch Dot ------------------------------------------------------------

#elif defined(ARDUINO_touch_dot_esp32s3)
constexpr int SDA_PIN = SDA;  // 5
constexpr int SCL_PIN = SCL;  // 6
constexpr int RST_PIN = 4;

// ---- Other boards: the default I2C pins of the board ----------------------

#elif defined(ARDUINO_ESP32_DEV)  // ESP32-WROOM, "ESP32 Dev Module"
constexpr int SDA_PIN = SDA;  // 21
constexpr int SCL_PIN = SCL;  // 22
constexpr int RST_PIN = 4;

#elif defined(ARDUINO_ARCH_RP2040)  // any other RP2040 or RP2350
constexpr int SDA_PIN = SDA;
constexpr int SCL_PIN = SCL;
constexpr int RST_PIN = 16;

#elif defined(ARDUINO_ARCH_STM32)
constexpr int SDA_PIN = SDA;  // D14 on a Nucleo-64
constexpr int SCL_PIN = SCL;  // D15 on a Nucleo-64
constexpr int RST_PIN = PB0;

#elif defined(ARDUINO_ARCH_AVR)
constexpr int SDA_PIN = SDA;  // A4 on a UNO
constexpr int SCL_PIN = SCL;  // A5 on a UNO
constexpr int RST_PIN = 3;    // D3

#else
#error "Board not recognized: select your UNIT board in Tools > Board, or replace the #include of DevLab_HX0805C2_Pins.h with your own SDA_PIN, SCL_PIN, RST_PIN and I2C_FREQ"
#endif

// ---------------------------------------------------------------------------
// Bus speed
// ---------------------------------------------------------------------------

#if defined(ARDUINO_ARCH_AVR)
constexpr uint32_t I2C_FREQ = 100000UL;  // 400 kHz fails through the level shifter on the UNO
#else
constexpr uint32_t I2C_FREQ = 400000UL;
#endif
