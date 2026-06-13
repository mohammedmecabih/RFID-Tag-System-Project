#include "RFIDManager.h"
#include <SPI.h>
#include <MFRC522.h>

// PINNAR (måste matcha kopplingen)
#define SS_PIN   5
#define RST_PIN  22

static MFRC522 rfid(SS_PIN, RST_PIN);

namespace RFIDManager {

bool begin() {
  Serial.println("Init RFID (RC522 via SPI)...");

  SPI.begin(18, 19, 23, SS_PIN); // SCK, MISO, MOSI, SS
  rfid.PCD_Init();

  delay(100);
  Serial.println("RFID init klar (RC522)");
  return true;
}

bool readUID(String &uidOut) {
  // Finns inget kort?
  if (!rfid.PICC_IsNewCardPresent()) return false;
  if (!rfid.PICC_ReadCardSerial()) return false;

  uidOut = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uidOut += "0";
    uidOut += String(rfid.uid.uidByte[i], HEX);
  }

  uidOut.toUpperCase();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  return true;
}

}