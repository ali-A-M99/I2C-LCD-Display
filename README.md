# 16x2 I2C LCD with Arduino

[![Compile sketches](https://github.com/ali-A-M99/LCD-PROJECT-Liquid-Crystal-Display-/actions/workflows/compile.yml/badge.svg)](https://github.com/ali-A-M99/LCD-PROJECT-Liquid-Crystal-Display-/actions/workflows/compile.yml)
![Board: Arduino Uno R3](https://img.shields.io/badge/board-Arduino%20Uno%20R3-00979D?logo=arduino&logoColor=white)
![Language: C++](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
[![License: MIT](https://img.shields.io/badge/license-MIT-green)](LICENSE)

Showing text on a 16x2 character LCD with an Arduino Uno R3, using only two signal wires through an I2C backpack.

## Sketches

| Sketch | What it does |
| --- | --- |
| [`lcd_i2c_hello`](lcd_i2c_hello/lcd_i2c_hello.ino) | Shows `Hello Arduino` on the top line and `Hello World` on the bottom line for 3 seconds, clears the screen for half a second, and repeats. |
| [`i2c_scanner`](i2c_scanner/i2c_scanner.ino) | Prints the I2C address of the LCD backpack, and of any other I2C device, to Serial Monitor. Use it when the screen stays blank. |

## Parts

- Arduino Uno R3 and a USB cable
- 16x2 character LCD (HD44780-compatible) with a PCF8574 I2C backpack soldered to its back
- 4 jumper wires

## Wire the display

| I2C backpack pin | Arduino Uno R3 |
| --- | --- |
| GND | GND |
| VCC | 5V |
| SDA | A4 |
| SCL | A5 |

On the Uno R3, the SDA and SCL pins next to AREF carry the same signals as A4 and A5, so you can use either pair.

## Install the library

In Arduino IDE, open **Tools → Manage Libraries**, search for **LiquidCrystal I2C**, and install the one by **Frank de Brabander**. The `Wire` library comes with the Arduino core.

With arduino-cli:

```sh
arduino-cli lib install "LiquidCrystal I2C"
```

## Run it

1. Open `lcd_i2c_hello/lcd_i2c_hello.ino` in Arduino IDE.
2. Select **Arduino Uno** and the board's port, then upload the sketch.
3. The backlight turns on, and the two lines appear. If the screen stays blank, see [Troubleshooting](#troubleshooting).

## How it works

1. A bare HD44780 LCD needs at least six Arduino pins. The PCF8574 backpack is an I/O expander: it receives bytes over I2C and drives the LCD's pins itself, so the Arduino only needs SDA and SCL.
2. `LiquidCrystal_I2C lcd(lcdAddress, lcdColumns, lcdRows)` creates the display at I2C address `0x27`, with 16 columns and 2 rows.
3. `lcd.init()` starts I2C and sets up the LCD, and `lcd.backlight()` switches the backlight on.
4. `lcd.setCursor(column, row)` counts from 0, so `setCursor(0, 1)` is the start of the bottom line.
5. `F("...")` keeps the text in flash memory instead of copying it into the Uno's 2 KB of RAM.
6. `lcd.clear()` empties the screen and moves the cursor back to the top-left corner.

## Troubleshooting

| What you see | What to do |
| --- | --- |
| Backlight on, but no text | Slowly turn the blue contrast potentiometer on the backpack with a small screwdriver until the text appears. |
| A row of solid blocks on the top line | The LCD has power but is not receiving commands. Check the SDA and SCL wires, then the address (next row). |
| Still nothing after checking the wiring | Upload `i2c_scanner`, open Serial Monitor at **9600 baud**, and put the address it prints into `lcdAddress`. Backpacks with a PCF8574 chip usually answer at `0x27`; those with a PCF8574A, at `0x3F`. |
| Backlight off | Check VCC and GND, and make sure the backlight jumper on the backpack is in place. |

## Related

- [Arduino fundamentals and actuators](https://github.com/ali-A-M99/Arduino-Fundamentals-Actuators): LEDs, serial output, a servo and DC motors.
- [Sensors and data processing](https://github.com/ali-A-M99/Sensors-Data-Processing): measuring distance with an HC-SR04 ultrasonic sensor.

## License

[MIT](LICENSE)
