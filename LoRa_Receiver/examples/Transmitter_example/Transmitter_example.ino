// Minimal example transmitter to test the LoRa receiver.
// Same pins and frequency as Receiver/Receiver.ino (433 MHz, ESP8266 / NodeMCU).
#include <LoRa.h>
#define SS 15
#define RST 16
#define DIO0 2

int counter = 0;

void setup() {
  Serial.begin(9600);
  while (!Serial);
  Serial.println("Transmitter Example");
  LoRa.setPins(SS, RST, DIO0);
  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa Error");
    while (1);
  }
}

void loop() {
  Serial.print("Sending packet: ");
  Serial.println(counter);

  LoRa.beginPacket();
  LoRa.print("Hello ");
  LoRa.print(counter);
  LoRa.endPacket();

  counter++;
  delay(2000);
}
