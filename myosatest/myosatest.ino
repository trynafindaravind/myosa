#include <PZEM004Tv30.h>

// Define your PZEM connection pins (modify if different)
#define RX_PIN 22
#define TX_PIN 21

// Define built-in LED pin manually (GPIO 2 is common for ESP32)
#define LED_BUILTIN 2  

PZEM004Tv30 pzem(Serial2, RX_PIN, TX_PIN);

float voltage, current, power, energy;
float overcurrentThreshold = 5.0; // in Amps

void setup() {
  Serial.begin(9600);
  pzem.setAddress(0x01);

  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  voltage = pzem.voltage();
  current = pzem.current();
  power   = pzem.power();
  energy  = pzem.energy();

  Serial.print("Voltage: "); Serial.print(voltage); Serial.println(" V");
  Serial.print("Current: "); Serial.print(current); Serial.println(" A");
  Serial.print("Power: "); Serial.print(power); Serial.println(" W");
  Serial.print("Energy: "); Serial.print(energy); Serial.println(" Wh");
  Serial.println("--------------------");

  if (current > overcurrentThreshold) {
    blinkBuiltinLED(5000); // Blink for 5 seconds
  }

  delay(1000);
}

void blinkBuiltinLED(int durationMs) {
  unsigned long startTime = millis();
  while (millis() - startTime < durationMs) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(500);
    digitalWrite(LED_BUILTIN, LOW);
    delay(500);
  }
}