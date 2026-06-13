#include "RFIDManager.h"
#include "ServerClient.h"


#include <SPI.h>
#include <MFRC522.h>


void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println(" Startar BlippBox");

  RFIDManager::begin();      // starta RFID
  ServerClient::begin();     // starta WiFi
}

void loop() {
  String uid;

  if (RFIDManager::readUID(uid)) {
    Serial.print(" Kort blippat: ");
    Serial.println(uid);

    ServerClient::postUID(uid);  // skickar till Java-server
    delay(1000);                 // undvik dubbel-läsning
  }
}
/*
// ----- PINNAR (matchar din koppling) -----
#define SS_PIN 5 // SDA / SS
#define RST_PIN 22 // RST

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(115200);
  while (!Serial); // Vänta på Serial (ESP32)

  SPI.begin(); // SCK=18, MISO=19, MOSI=23 (ESP32 default)
  mfrc522.PCD_Init(); // Initiera RFID-läsaren

  Serial.println("RFID-läsare redo. Håll kort/tagg mot läsaren...");
}

void loop() {
  // Kolla om nytt kort finns
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Försök läsa kortets UID
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Skriv ut UID
  Serial.print("Kort upptäckt! UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) {
      Serial.print("0");
    }
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  // Avsluta kommunikationen med kortet
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  delay(1000); // liten paus
}








//körs en gång när ESP32 startas
/*void setup() {
  Serial.begin(115200); //Startar serial kommunikation 
  if (!RFIDManager::begin()) { // kontroll för RFID
    Serial.println("RFID init misslyckades");
    while (1); // stoppar programmet helt när någon fel inträffas. 
  }
  ServerClient::begin(); //starta WIFI
}

void loop() {
  String uid; // variabel för kortets UID
  if (RFIDManager::readUID(uid)) { // läser kortets UID och returnerar true om kortet blipps
    Serial.print("Kort blippat: ");
    Serial.println(uid);
    ServerClient::postUID(uid); // skickar UID till java netwrok via HTTP
  }
  delay(10);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Startar ESP32...");
  ServerClient::begin();   // kopplar upp WiFi
}

void loop() {
  static unsigned long last = 0;

  if (millis() - last > 5000) {   // var 5:e sekund
    last = millis();
    Serial.println("Skickar test till server");
    ServerClient::postUID("TEST-FROM-ESP32");
  }
}*/




