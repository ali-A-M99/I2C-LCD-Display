/*
  I2C scanner
  Lists the address of every I2C device on the bus, so you know which
  address to put in lcd_i2c_hello (LCD backpacks usually answer at 0x27 or 0x3F).

  Wiring: the same as lcd_i2c_hello (SDA -> A4, SCL -> A5, VCC -> 5V, GND -> GND).

  Output (Serial Monitor, 9600 baud): one line per device found, then a
  summary. The scan repeats every 5 seconds.
*/

#include <Wire.h>

const unsigned long scanGapMs = 5000;

void setup() {
  Wire.begin();
  Serial.begin(9600);
  while (!Serial) {
    // wait for the serial port on boards with native USB; returns at once on the Uno
  }
  Serial.println(F("I2C scanner"));
}

void loop() {
  byte devicesFound = 0;

  // Addresses 0x00-0x07 and 0x78-0x7F are reserved by the I2C standard.
  for (byte address = 0x08; address < 0x78; address++) {
    Wire.beginTransmission(address);
    const byte result = Wire.endTransmission();

    if (result == 0) {
      Serial.print(F("Device found at 0x"));
      if (address < 0x10) {
        Serial.print('0');
      }
      Serial.println(address, HEX);
      devicesFound++;
    }
  }

  if (devicesFound == 0) {
    Serial.println(F("No I2C devices found. Check SDA, SCL, VCC and GND."));
  } else {
    Serial.print(devicesFound);
    Serial.println(F(" device(s) found."));
  }
  Serial.println();

  delay(scanGapMs);
}
