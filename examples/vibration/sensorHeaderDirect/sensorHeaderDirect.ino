/**
 * @file sensorHeaderDirect.ino
 * @brief Reads the SIGNAL pin of the vibration sensor with an analog input of
 *        your board.
 *
 * This does not use I2C. SIGNAL is the sensor itself, before any processing by
 * the module. It has two levels:
 *
 *   about VCC      contact open
 *   about VCC / 2  contact closed (two 4.7k resistors divide VCC)
 *
 * VCC / 2 is not a valid digital LOW, so digitalRead() does not work: the pin
 * must be an analog input. The contact may rest open or closed; vibration is
 * seen as changes between the two levels.
 *
 * Wiring (header J2 of the module):
 *   SIGNAL -> SIGNAL_PIN
 *   GND    -> GND
 *   VCC    -> the supply of the board: 3.3 V, or 5 V on a 5 V board (AVR)
 * Do not power the module with 5 V on a 3.3 V board: SIGNAL follows VCC.
 *
 *   Pulsar RP2350A and other RP2040/RP2350: GPIO26
 *   ESP32: GPIO4          STM32: PA0          AVR: A0
 *
 * Open the Serial plotter (or monitor) at 115200 baud. Every 20 ms it prints
 * the lowest and highest reading of that interval, so short pulses are not
 * lost, and the number of changes of the contact.
 *
 * @author Jonathan Mejorado
 * @organization UNIT Electronics MX
 */

#include <Arduino.h>

#if defined(ARDUINO_ARCH_AVR)
constexpr int SIGNAL_PIN = A0;
#elif defined(ARDUINO_ARCH_STM32)
constexpr int SIGNAL_PIN = PA0;
#elif defined(ARDUINO_ARCH_ESP32)
constexpr int SIGNAL_PIN = 4;
#else
constexpr int SIGNAL_PIN = 26;
#endif

// Same thresholds as the module, on a 0..4095 scale.
constexpr uint16_t CLOSED_BELOW = 2500U;
constexpr uint16_t OPEN_ABOVE = 3500U;
constexpr uint32_t REPORT_MS = 20U;

bool closed = false;
uint16_t lowest = 4095U;
uint16_t highest = 0U;
uint16_t changes = 0U;
uint32_t lastReportMs = 0U;

uint16_t readSignal() {
#if defined(ARDUINO_ARCH_AVR)
  return (uint16_t)analogRead(SIGNAL_PIN) << 2;  // 10 bits -> 0..4095
#else
  return (uint16_t)analogRead(SIGNAL_PIN);
#endif
}

void setup() {
  Serial.begin(115200);
#if !defined(ARDUINO_ARCH_AVR)
  analogReadResolution(12);
#endif
  delay(500);
  closed = readSignal() < CLOSED_BELOW;
}

void loop() {
  const uint16_t value = readSignal();
  if (value < lowest) lowest = value;
  if (value > highest) highest = value;

  if ((!closed && value < CLOSED_BELOW) || (closed && value > OPEN_ABOVE)) {
    closed = !closed;
    ++changes;
  }

  if (millis() - lastReportMs < REPORT_MS) return;
  lastReportMs = millis();
  Serial.print("min:");
  Serial.print(lowest);
  Serial.print(" max:");
  Serial.print(highest);
  Serial.print(" changes:");
  Serial.println(changes);
  lowest = 4095U;
  highest = 0U;
  changes = 0U;
}
