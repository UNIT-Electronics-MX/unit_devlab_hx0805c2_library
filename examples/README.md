# HX0805-C2 Arduino examples

Pins are set for ESP32, RP2040/RP2350, STM32 and AVR; check them against your board.
Open Serial at 115200 baud.

| Sketch | Purpose |
|---|---|
| [vibration/basic](vibration/basic) | Shortest reading of the vibration state. |
| [i2c/findModule](i2c/findModule) | Find the module at any address and reconnect. |
| [i2c/changeAddress](i2c/changeAddress) | `scan`, `use`, `change`, `reset`, `read`, `info` from Serial. |
| [digital/resetPin](digital/resetPin) | Reset the module from a board pin wired to RST (TP1). |
| [advanced/multiHX0805C2](advanced/multiHX0805C2) | Several modules, with automatic addresses. |
| [led/userLed](led/userLed) | User LED and pulse time. |
| [vibration/sensorHeaderDirect](vibration/sensorHeaderDirect) | Read the SIGNAL pin with an analog input of the board, without I2C. |
| [vibration/serialAdcRawPlot](vibration/serialAdcRawPlot) | Plot the raw ADC signal. |
| [vibration/vibrationActivityReader](vibration/vibrationActivityReader) | Activity, contact state, transitions and overflow. |
