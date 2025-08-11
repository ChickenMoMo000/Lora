#include <SPI.h>
#include <LoRa.h>

#define ss 5
#define rst 14
#define dio0 2

String inputText = "";

void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println("LoRa Sender - Type a message:");

  LoRa.setPins(ss, rst, dio0);

  while (!LoRa.begin(433E6)) {
    Serial.println("LoRa init failed. Retrying...");
    delay(1000);
  }

  LoRa.setSyncWord(0xF3);
  Serial.println("LoRa Initializing OK!");
}

void loop() {
  if (Serial.available()) {
    inputText = Serial.readStringUntil('\n');
    inputText.trim();  // remove any trailing newline or spaces

    if (inputText.length() > 0) {
      Serial.print("Sending: ");
      Serial.println(inputText);

      LoRa.beginPacket();
      LoRa.print(inputText);
      LoRa.endPacket();
    }
  }
}
