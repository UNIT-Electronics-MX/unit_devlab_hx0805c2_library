# HX0805-C2 Arduino examples

Check the SDA and SCL definitions against your board before uploading. Open
the Serial Monitor or Serial Plotter at 115200 baud.

| Sketch | Purpose |
|---|---|
| [i2c_scanner](i2c/i2c_scanner) | List devices that respond on the I2C bus. |
| [changeAddress](i2c/changeAddress) | Reassign a verified sensor using the DDP master. |
| [sensorChangeAddress](i2c/sensorChangeAddress) | Find, read, reassign or restore a sensor from the Serial Monitor. |
| [twoSensors](i2c/twoSensors) | Read two sensors on one bus and pulse their LEDs individually. |
| [userLed](led/userLed) | Control the indicator LED and its pulse duration. |
| [serialAdcRawPlot](vibration/serialAdcRawPlot) | Plot the raw PA2 ADC signal. |
| [vibrationActivityReader](vibration/vibrationActivityReader) | Read processed activity, contact state, transitions and overflow. |
| [motorVibrationMonitor](vibration/motorVibrationMonitor) | Monitor vibration on a motor using processed activity. |
