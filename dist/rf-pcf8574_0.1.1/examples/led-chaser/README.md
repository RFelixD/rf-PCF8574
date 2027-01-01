# PCF8574 LED Chaser

Example project for running blinking and LED chaser patterns with one PCF8574
at I2C address `0x20`.

## Wiring

| ESP32 signal | PCF8574 pin |
|---|---|
| GPIO 8 | SDA |
| GPIO 9 | SCL |
| 3.3 V | VCC |
| GND | GND |

Connect external I2C pull-up resistors if required. The example disables the
ESP32's internal I2C pull-ups.

## Build

From this directory:

```powershell
idf.py set-target esp32
idf.py build
idf.py -p COM3 flash monitor
```
