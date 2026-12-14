/**
 * @file resetPin.ino
 * @brief Resets the HX0805-C2 vibration sensor module from a digital pin of your board.
 *
 * Wiring, besides SDA, SCL, VCC and GND:
 *
 *   RST_PIN  ->  RST pin of the module (NRST of its microcontroller; test
 *                point TP1 on the board)
 *
 *   Pulsar RP2350A: D3 (GPIO16)   Other RP2040/RP2350: GPIO16
 *   ESP32: GPIO4                  STM32: PB0              AVR: D3
 *
 * Type "r" in Serial (115200 baud). The sketch holds RST low, checks that the
 * module stops answering, releases it and waits for it to come back. The I2C
 * address is kept, so the module answers at the same address as before.
 *
 * The reset is active LOW: a LOW pulse resets the module and a HIGH pulse does
 * nothing. The pin is only driven LOW or left floating, never HIGH: the module
 * has its own pull-up.
 *
 * Release RST (INPUT) before anything else, as setup() does. An RP2040/RP2350
 * pin that no sketch has configured reads LOW at start, and with RST wired to it
 * the module stays in reset and does not answer.
 *
 * Compatible with ESP32, RP2040/RP2350, STM32 and AVR.
 *
 * @author Jonathan Mejorado
 * @organization UNIT Electronics MX
 */

#include <Arduino.h>
#include <Wire.h>
#include <DevLab_HX0805C2.h>

// SDA_PIN, SCL_PIN, RST_PIN and I2C_FREQ for the selected board. For custom
// wiring replace this line with your own values (see the file).
#include <DevLab_HX0805C2_Pins.h>

DevLab_HX0805C2 sensor(Wire, DevLab_HX0805C2::DEFAULT_ADDRESS, I2C_FREQ);
bool connected = false;

// The module is expected at the factory address. If it was moved to another
// one, locate() searches the bus for it. Returns false while there is no module.
bool findModule() {
  if (connected) return true;
  if (!sensor.locate()) {
    Serial.println("Searching for the HX0805-C2 vibration sensor module...");
    delay(1000U);
    return false;
  }
  connected = true;
  Serial.print("HX0805-C2 vibration sensor module at 0x");
  Serial.println(sensor.address(), HEX);
  Serial.println("Type r to reset it");
  return true;
}

void holdReset() {
  digitalWrite(RST_PIN, LOW);
  pinMode(RST_PIN, OUTPUT);
}

void releaseReset() {
  pinMode(RST_PIN, INPUT);
}

void resetModule() {
  Serial.println("RST low...");
  holdReset();
  delay(50U);
  uint8_t reported = 0U;
  const bool stillAnswers = sensor.readAddress(reported);
  delay(500U);
  releaseReset();
  delay(300U);  // Boot time.

  if (stillAnswers) {
    Serial.println("FAIL: the module kept answering. Check the wire to RST.");
    return;
  }
  Serial.println("OK: the module stopped answering while RST was low");

  connected = false;
  if (findModule()) Serial.println("OK: the module is back");
}

void setup() {
  releaseReset();
  Serial.begin(115200);
  delay(500);
  sensor.beginRecovered(SDA_PIN, SCL_PIN);
}

void loop() {
  if (!findModule()) return;

  if (Serial.available() > 0 && Serial.read() == 'r') resetModule();
}
