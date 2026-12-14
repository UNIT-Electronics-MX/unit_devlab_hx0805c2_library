/**
 * @file userLed.ino
 * @brief Controls the HX0805-C2 built-in indicator LED over I2C and prints the
 *        raw ADC reading.
 *
 * ledOn() and ledOff() switch the LED, and ledPulse() lights it for the
 * stored pulse time (setPulseTime / readPulseTime) and turns it off by
 * itself. The device cannot report whether the LED is lit, so the sketch only
 * reports whether each command was acknowledged.
 *
 * Serial commands (115200 baud):
 *   on            turn the LED on
 *   off           turn the LED off
 *   pulse         one timed pulse (duration set with "time")
 *   time <ms>     pulse duration, 25..1000 in steps of 25 (stored in device)
 *   read          print the pulse time and one ADC reading
 *
 * @author Jonathan Mejorado
 * @organization UNIT Electronics MX
 */

#include <Arduino.h>
#include <Wire.h>
#include <DevLab_HX0805C2.h>

#if defined(ARDUINO_ARCH_RP2040) || defined(ARDUINO_ARCH_RP2350)
  #define I2C_BUS Wire
  #if defined(PIN_WIRE1_SDA) && defined(PIN_WIRE1_SCL) && \
      PIN_WIRE1_SDA == 24U && PIN_WIRE1_SCL == 25U
    // Pulsar connector pins.
    constexpr int SDA_PIN = 24;
    constexpr int SCL_PIN = 25;
    constexpr int RST_PIN = 16;  // D3 on the Pulsar
  #else
    // Generic RP2040/RP2350 wiring.
    constexpr int SDA_PIN = 12;
    constexpr int SCL_PIN = 13;
    constexpr int RST_PIN = 16;
  #endif
  constexpr uint32_t I2C_FREQ = 400000UL;
#elif defined(ARDUINO_ARCH_ESP32)
  #define I2C_BUS Wire
  constexpr int SDA_PIN = 6;
  constexpr int SCL_PIN = 7;
  constexpr int RST_PIN = 4;
  constexpr uint32_t I2C_FREQ = 400000UL;
#elif defined(ARDUINO_ARCH_STM32)
  // STM32duino: default I2C pins of the selected board.
  #define I2C_BUS Wire
  constexpr int SDA_PIN = SDA;
  constexpr int SCL_PIN = SCL;
  constexpr int RST_PIN = PB0;
  constexpr uint32_t I2C_FREQ = 400000UL;
#elif defined(ARDUINO_ARCH_AVR)
  // AVR has fixed I2C pins (Uno/Nano: A4/A5, Mega: 20/21, Leonardo: 2/3);
  // SDA/SCL come from the board variant and begin() ignores the pin numbers.
  #define I2C_BUS Wire
  constexpr int SDA_PIN = SDA;
  constexpr int SCL_PIN = SCL;
  constexpr int RST_PIN = 3;
  constexpr uint32_t I2C_FREQ = 100000UL;  // 400 kHz fails through the level shifter on the UNO
#else
#error "Use an ESP32, RP2040, RP2350, STM32, or AVR master"
#endif

constexpr uint8_t SENSOR_ADDRESS = DevLab_HX0805C2::kFactoryAddress;

DevLab_HX0805C2 sensor(I2C_BUS, SENSOR_ADDRESS, I2C_FREQ);

static void printHelp() {
  Serial.println("Commands: on | off | pulse | time <ms> | read");
}

static void printReading() {
  uint16_t ms = 0U;
  if (sensor.readPulseTime(ms)) {
    Serial.print("pulse time = ");
    Serial.print(ms);
    Serial.println(" ms");
  } else {
    Serial.println("ERROR: pulse time read failed");
  }

  uint16_t raw = 0U;
  if (sensor.readRaw(raw)) {
    Serial.print("adc0=");
    Serial.println(raw);
  } else {
    Serial.println("ERROR: ADC read failed");
  }
}

static void handleCommand(String line) {
  line.trim();
  line.toLowerCase();
  if (line.length() == 0) return;

  if (line == "on") {
    Serial.println(sensor.ledOn() ? "LED on" : "ERROR: on failed");
  } else if (line == "off") {
    Serial.println(sensor.ledOff() ? "LED off" : "ERROR: off failed");
  } else if (line == "pulse") {
    Serial.println(sensor.ledPulse() ? "pulse started" : "ERROR: pulse failed or one is still running");
  } else if (line.startsWith("time ")) {
    const long ms = line.substring(5).toInt();
    if (ms < 25L || ms > 1000L || ms % 25L != 0L) {
      Serial.println("ERROR: time must be 25..1000 in steps of 25");
    } else {
      Serial.println(sensor.setPulseTime((uint16_t)ms) ? "pulse time stored" : "ERROR: time failed");
    }
  } else if (line == "read") {
    printReading();
  } else {
    printHelp();
  }
}

void setup() {
  // RST wire to the module (optional). Release it: an unconfigured pin can hold the module in reset.
  pinMode(RST_PIN, INPUT);
  Serial.begin(115200);
  // Wait 3 s so the Serial monitor can attach before the sensor status is printed.
  delay(3000U);

  sensor.beginRecovered(SDA_PIN, SCL_PIN);
  if (!sensor.busReady()) {
    Serial.println("ERROR: I2C bus is blocked");
    return;
  }

  // Also finds a single sensor whose address was changed.
  if (!sensor.locate()) {
    Serial.println("ERROR: no HX0805-C2 found, or several (set SENSOR_ADDRESS)");
    return;
  }

  sensor.printInfo();
  printHelp();
}

void loop() {
  static String line;
  while (Serial.available() > 0) {
    const char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (sensor.isConnected()) {
        handleCommand(line);
      } else if (line.length() > 0) {
        Serial.println("ERROR: HX0805-C2 not verified");
      }
      line = "";
    } else {
      line += c;
    }
  }
}
