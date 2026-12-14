# DevLab_HX0805C2

Arduino library for the UNIT Electronics HX0805-C2 (UE0144) vibration sensor
using the DevLab Device Protocol (DDP) over I2C. The module ships at the 7-bit
address `0x25` and identifies itself as DDP device `0x0105`.

## Installation

Install `DevLabDDP` (1.2.0 or newer) and `DevLab_Interface` (1.4.0 or newer) using the Arduino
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

## API

Methods return `false` on any failure.

| Method | What it does |
|---|---|
| `begin()` / `begin(sda, scl, clock)` | Start the bus and verify the module. |
| `beginRecovered(sda, scl)` | The same, releasing a stuck bus first. |
| `busReady()`, `isConnected()`, `printInfo(out)` | Bus state, module verified, device information. |
| `address()`, `connect(address)` | Address in use; talk to the module at another address. |
| `findDevices(list, max)`, `locate()` | Search for modules of this type. |
| `readAddress(value)`, `usingStoredAddress(stored)` | Address reported by the module and where it comes from. |
| `changeAddress(newAddress)` | Store a new address (`0x08`-`0x77`). |
| `resetFactoryAddress()` | Restore `0x25` and the factory activity settings. |
| `restart()` | Restart the module. Unsaved settings are lost. |
| `readRaw(value)` | 12-bit ADC reading of PA2 (sampled every 5 ms). |
| `readActivity(activity)` | Activity, contact state, overflow and transitions of the last window. |
| `readConfig(config)`, `setConfig(config)` | Activity settings; `setConfig` applies them in RAM. |
| `saveConfig()` | Write the current settings to Flash. |
| `clearActivity()` | Clear activity, transition counter and overflow. |
| `ledOn()`, `ledOff()`, `ledPulse()` | User LED. |
| `setPulseTime(ms)`, `readPulseTime(ms)` | Pulse length, 25-1000 ms in steps of 25. |

`setAddress()` still builds but is deprecated: use `connect()`.

`setConfig()` limits: the thresholds differ by at least 100 ADC counts, debounce
0-50 ms, window 50-2000 ms and hold 10-2550 ms (multiples of 10 ms), minimum
transitions 1-255.

## Firmware

`readConfig()` and `setConfig()` need module firmware 2.1 or newer (or 1.1).
Firmware 2.0 exchanges the settings one byte at a time and does not work with them.

See the [examples](examples/README.md).
