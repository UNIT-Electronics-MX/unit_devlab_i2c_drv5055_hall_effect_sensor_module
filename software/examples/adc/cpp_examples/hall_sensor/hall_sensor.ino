#include <Arduino.h>

// Set an ADC-capable host pin. Wire J2 SIG to this pin and share GND.
// The ADC input must support the voltage delivered by J2 SIG.
constexpr int HALL_ADC_PIN = A0;

void setup() {
  Serial.begin(115200);
  pinMode(HALL_ADC_PIN, INPUT);
}

void loop() {
  Serial.print("Host ADC counts: ");
  Serial.println(analogRead(HALL_ADC_PIN));
  delay(100);
}
