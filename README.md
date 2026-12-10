# DevLab_HX0805C2

Arduino library for the UNIT Electronics HX0805-C2 (UE0144) vibration sensor
using the DevLab Device Protocol (DDP) over I2C. The module ships at the 7-bit
address `0x25` and identifies itself as DDP device `0x0105`.

## Installation

Install `DevLabDDP` (1.1.1 or newer) and `DevLab_Interface` using the Arduino
Library Manager. Place this repository in your Arduino sketchbook's
`libraries` directory or install it as a ZIP.

## Quick start

Connect the module to the board's default I2C pins and open the Serial Monitor
at 115200 baud. For other pins, use `sensor.begin(sda, scl)`.

```cpp
#include <DevLab_HX0805C2.h>

DevLab_HX0805C2 sensor;

void setup() {
  Serial.begin(115200);
  delay(500);
  if (!sensor.begin() && !sensor.locate()) {
    Serial.println("HX0805-C2 not found");
  }
}

void loop() {
  DevLab_HX0805C2::Activity activity;
  if (sensor.readActivity(activity)) {
    Serial.println(activity.active ? "Vibration detected" : "Idle");
  }
  delay(250);
}
```

## Sensor operations

- `readActivity()` reports activity, contact state, overflow and the number of
  transitions in the last complete measurement window.
- `readRaw()` returns the 12-bit PA2 ADC reading (0–4095). The firmware samples
  PA2 every 5 ms.
- `readConfig()` and `setConfig()` read and apply activity settings. The close
  and open thresholds must differ by at least 100 ADC counts. Debounce accepts
  0–50 ms, the window 50–2000 ms and hold 10–2550 ms. Window and hold are set in
  multiples of 10 ms. Minimum transitions accepts 1–255.
- `saveConfig()` writes the current settings to Flash. `clearActivity()`
  clears the activity, transition counter and overflow.
- `locate()` tries the selected address first and then searches the bus for
  a single matching sensor. `findDevices()` lists matching addresses. Give each
  sensor its own address before connecting several to the same bus.
- `changeAddress()` stores a new address in the range `0x08`–`0x77`.
  `resetFactoryAddress()` restores `0x25` and the factory activity settings.
- `ledOn()`, `ledOff()` and `ledPulse()` control the indicator LED.
  `setPulseTime()` accepts 25–1000 ms in steps of 25 ms.
- `beginRecovered()` can recover an I2C bus held low by a slave.

See the [examples](examples/README.md) for Serial Monitor, Serial Plotter,
address management and LED sketches.
