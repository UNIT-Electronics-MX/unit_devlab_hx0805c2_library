/**
 * @file basic.ino
 * @brief Basic use of the HX0805-C2 vibration sensor module: connects and shows one reading or action.
 *
 * Works with the factory address and also if the module address was changed:
 * locate() searches the bus for it, and again if it is unplugged.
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

// Does one reading or action. Returns false if the module stopped answering.
bool doStep() {
  DevLab_HX0805C2::Activity activity;
  if (!sensor.readActivity(activity)) return false;
  Serial.print("Vibration: ");
  Serial.print(activity.active ? "detected" : "idle");
  Serial.print("  (transitions ");
  Serial.print(activity.transitions);
  Serial.println(")");
  delay(200U);
  return true;
}

void setup() {
  // RST wire to the module (optional). Release it: an unconfigured pin can hold the module in reset.
  pinMode(RST_PIN, INPUT);
  Serial.begin(115200);
  delay(500);
  sensor.beginRecovered(SDA_PIN, SCL_PIN);
}

void loop() {
  if (!connected) {
    if (!sensor.locate()) {
      Serial.println("HX0805-C2 vibration sensor module not found; check wiring, power and firmware");
      delay(1000U);
      return;
    }
    connected = true;
    sensor.printInfo(Serial);
  }
  if (!doStep()) {
    Serial.println("Module lost");
    connected = false;
  }
}
