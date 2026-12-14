# HX0805-C2 Arduino examples

Select your board in **Tools > Board**: [`DevLab_HX0805C2_Pins.h`](../src/DevLab_HX0805C2_Pins.h)
then sets the pins of its QWIIC connector. Pick the exact model (for example
*PULSAR ESP32-C6*, not *ESP32C6 Dev Module*, which uses other pins). Other boards
stop the build with *Board not recognized*. For them, or for custom
wiring, replace the `#include` of that file with your own `SDA_PIN`, `SCL_PIN`,
`RST_PIN` and `I2C_FREQ`.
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
