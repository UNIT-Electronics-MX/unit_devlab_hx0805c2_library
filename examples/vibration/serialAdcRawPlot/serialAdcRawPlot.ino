// Streams the 12-bit PA2 signal for the Arduino Serial Plotter.
#include <Arduino.h>
#include <Wire.h>
#include <DevLab_HX0805C2.h>

// SDA_PIN, SCL_PIN, RST_PIN and I2C_FREQ for the selected board. For custom
// wiring replace this line with your own values (see the file).
#include <DevLab_HX0805C2_Pins.h>

constexpr uint8_t SENSOR_ADDRESS = DevLab_HX0805C2::kFactoryAddress;

DevLab_HX0805C2 sensor(Wire, SENSOR_ADDRESS, I2C_FREQ);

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
  }
}

void loop() {
  uint16_t raw;
  if (sensor.readRaw(raw)) {
    Serial.println(raw);
  }
  delay(20U);
}
