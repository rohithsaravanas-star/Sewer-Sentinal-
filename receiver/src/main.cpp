#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>

#define SS 5
#define RST 14
#define DIO0 2

void setup() {

    Serial.begin(115200);

    SPI.begin(18,19,23,5);
    LoRa.setPins(SS, RST, DIO0);

    if (!LoRa.begin(433E6)) {
        Serial.println("LoRa Init Failed");
        while (1);
    }

    Serial.println("Sewer Sentinel Receiver Ready");
}

void loop() {

    int packetSize = LoRa.parsePacket();

    if (packetSize) {

        Serial.print("Received: ");

        while (LoRa.available()) {
            String data = LoRa.readString();
            Serial.println(data);
        }
    }
}
