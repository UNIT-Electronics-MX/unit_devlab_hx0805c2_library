/**
 * @file findModule.ino
 * @brief Finds vibration sensors without knowing their address.
 *
 * findDevices()  lists every vibration sensor on the bus.
 * connect()      selects which one to talk to (it does not change the module).
 * locate()       reconnects: tries the current address, otherwise searches.
 *
 * None of them writes to the module; to store a new address see the
 * changeAddress example.
 *
 * At start each module found blinks its LED. After that it prints a reading from one
 * of them and searches again if it stops answering.
 *
 * Open the Serial monitor at 115200 baud.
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

constexpr uint8_t MAX_MODULES = 8U;

DevLab_HX0805C2 sensor(Wire, DevLab_HX0805C2::DEFAULT_ADDRESS, I2C_FREQ);
bool connected = false;

void printAddress(uint8_t address) {
  Serial.print("0x");
  if (address < 0x10U) Serial.print('0');
  Serial.print(address, HEX);
}

// Reads the module once and prints the value.
bool printReading() {
  DevLab_HX0805C2::Activity activity;
  if (!sensor.readActivity(activity)) return false;
  Serial.print("vibration: ");
  Serial.print(activity.active ? "detected" : "idle");
  Serial.print("  transitions: ");
  Serial.println(activity.transitions);
  return true;
}

void listModules() {
  uint8_t list[MAX_MODULES];
  const uint8_t count = sensor.findDevices(list, MAX_MODULES);
  Serial.print("Modules found: ");
  Serial.println(count);

  for (uint8_t i = 0U; i < count; ++i) {
    if (!sensor.connect(list[i])) continue;
    Serial.print("  ");
    printAddress(list[i]);
    Serial.println(sensor.ledPulse() ? "  (LED blinked)" : "");
    delay(500U);
  }

  // Stay with the first one.
  if (count > 0U) sensor.connect(list[0]);
}

void showConnection() {
  Serial.print("Connected to ");
  printAddress(sensor.address());
  Serial.println(".");
}

void setup() {
  // RST wire to the module (optional). Release it: an unconfigured pin can hold the module in reset.
  pinMode(RST_PIN, INPUT);
  Serial.begin(115200);
  // Wait 3 s so the Serial monitor can attach before the results are printed.
  delay(3000U);

  sensor.beginRecovered(SDA_PIN, SCL_PIN);
  if (!sensor.busReady()) {
    Serial.println("ERROR: I2C bus is blocked");
  }

  listModules();
  connected = sensor.isConnected();
  if (connected) showConnection();
}

void loop() {
  if (!connected) {
    connected = sensor.locate();
    if (connected) {
      showConnection();
    } else {
      Serial.println("Searching... (no module, or more than one)");
      delay(1000U);
    }
    return;
  }

  if (!printReading()) {
    Serial.println("Module lost");
    connected = false;
    return;
  }
  delay(500U);
}
