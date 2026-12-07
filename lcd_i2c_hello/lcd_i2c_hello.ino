/*
  LCD I2C hello
  Shows two lines of text on a 16x2 character LCD through an I2C backpack,
  clears the screen for a moment, then shows them again.

  Wiring (I2C backpack -> Arduino Uno R3):
    GND -> GND
    VCC -> 5V
    SDA -> A4
    SCL -> A5

  Library: "LiquidCrystal I2C" by Frank de Brabander (Arduino Library Manager).

  Blank screen? Run the i2c_scanner sketch to find the address (usually 0x27
  or 0x3F) and turn the blue contrast potentiometer on the backpack.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const byte lcdAddress = 0x27;  // I2C address of the PCF8574 backpack
const byte lcdColumns = 16;
const byte lcdRows = 2;

const unsigned long showTimeMs = 3000;   // how long the text stays on screen
const unsigned long blankTimeMs = 500;   // pause with an empty screen

LiquidCrystal_I2C lcd(lcdAddress, lcdColumns, lcdRows);

void setup() {
  lcd.init();
  lcd.backlight();
}

void loop() {
  lcd.setCursor(0, 0);  // column 0, top row
  lcd.print(F("Hello Arduino"));
  lcd.setCursor(0, 1);  // column 0, bottom row
  lcd.print(F("Hello World"));
  delay(showTimeMs);

  lcd.clear();
  delay(blankTimeMs);
}
