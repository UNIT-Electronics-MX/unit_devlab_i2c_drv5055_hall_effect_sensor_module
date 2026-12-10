#include <Arduino.h>
#include <Wire.h>

#if defined(PIN_WIRE1_SDA) && defined(PIN_WIRE1_SCL) && \
    PIN_WIRE1_SDA == 24U && PIN_WIRE1_SCL == 25U
TwoWire &i2cBus = Wire1;
#else
TwoWire &i2cBus = Wire;
#endif

void setup() {
  Serial.begin(115200);
#if defined(ARDUINO_PULSAR_ESP32C6)
  i2cBus.begin(6, 7);
#else
  i2cBus.begin();
#endif
  i2cBus.setClock(100000);

  Serial.println("UE0139 DRV5055 I2C scanner");
  Serial.println("A detected address does not define the measurement protocol.");
}

void loop() {
  uint8_t devices = 0;

  Serial.println("Scanning...");
  for (uint8_t address = 1; address < 127; ++address) {
    i2cBus.beginTransmission(address);
    const uint8_t error = i2cBus.endTransmission();

    if (error == 0) {
      Serial.print("I2C response at 0x");
      if (address < 0x10) {
        Serial.print('0');
      }
      Serial.println(address, HEX);
      ++devices;
    } else if (error == 4) {
      Serial.print("Unknown bus error at 0x");
      if (address < 0x10) {
        Serial.print('0');
      }
      Serial.println(address, HEX);
    }
  }

  if (devices == 0) {
    Serial.println("No I2C devices found.");
  } else {
    Serial.print("Devices found: ");
    Serial.println(devices);
  }

  delay(2000);
}
