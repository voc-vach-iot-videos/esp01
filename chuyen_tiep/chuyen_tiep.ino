#include <SoftwareSerial.h>

SoftwareSerial esp(2, 3); // RX=D2, TX=D3

void setup() {
  Serial.begin(9600);
  esp.begin(9600);
}

void loop() {
  if (Serial.available()) esp.write(Serial.read());
  if (esp.available()) Serial.write(esp.read());
}
