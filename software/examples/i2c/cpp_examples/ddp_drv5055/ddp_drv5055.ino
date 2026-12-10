#include <Arduino.h>
#include <Wire.h>
#include <DevLab_HallEffect.h>

constexpr uint32_t I2C_CLOCK = 100000UL;

#if defined(PIN_WIRE1_SDA) && defined(PIN_WIRE1_SCL) && \
    PIN_WIRE1_SDA == 24U && PIN_WIRE1_SCL == 25U
// The Pulsar RP2350 connector uses Wire1.
TwoWire &i2cBus = Wire1;
#else
TwoWire &i2cBus = Wire;
#endif

DevLab_HallEffect hall(i2cBus, DevLab_HallEffect::DEFAULT_ADDRESS, I2C_CLOCK);
bool analog_ready = false;

void setup() {
  Serial.begin(115200);
  delay(500);

#if defined(ARDUINO_PULSAR_ESP32C6)
  const bool connected = hall.begin(6, 7, I2C_CLOCK);
#else
  const bool connected = hall.begin();
#endif
  if (!connected) {
    Serial.println("UE0139 not identified. Check wiring and I2C address.");
    return;
  }
  hall.printInfo(Serial);
  analog_ready = (hall.deviceInfo().capabilities & DDP_CAP_ANALOG_INPUT) != 0U;
  if (!analog_ready) {
    Serial.println("The target does not announce DDP ANALOG_INPUT.");
  }
}

void loop() {
  if (!analog_ready) {
    delay(500);
    return;
  }

  // Preserve all 16 bits so the firmware's 0xFFFF sentinel stays visible.
  uint8_t sample[2];
  if (!hall.protocol().readCommand(hall.address(), CMD_READ_ADC0,
                                   sample, sizeof(sample), 5U)) {
    Serial.println("Hall DDP read failed.");
    delay(100);
    return;
  }

  const uint16_t raw = uint16_t(sample[0]) | (uint16_t(sample[1]) << 8);
  if (raw > 4095U) {
    Serial.println("Hall ADC sample is invalid.");
  } else {
    Serial.print("Hall raw: ");
    Serial.println(raw);
  }
  delay(100);
}
