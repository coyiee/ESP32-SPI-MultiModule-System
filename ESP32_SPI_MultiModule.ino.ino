#include <SPI.h>
#include <MFRC522.h>
#include <MD_Parola.h>
#include <MD_MAX72xx.h>

// ========== PIN DEFINITIONS ==========
#define RFID_SS 5
#define RFID_RST 22

#define MATRIX_CS 15

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1

// ========== OBJECTS ==========
MFRC522 rfid(RFID_SS, RFID_RST);
MD_Parola matrix = MD_Parola(HARDWARE_TYPE, MATRIX_CS, MAX_DEVICES);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Initializing SPI Multi-Module System...");

  SPI.begin(18, 19, 23);  // SCK, MISO, MOSI

  // Initialize RFID
  rfid.PCD_Init();
  Serial.println("RFID RC522 Initialized Successfully");

  // Initialize Matrix
  matrix.begin();
  matrix.setIntensity(5);
  matrix.displayClear();
  matrix.displayText("READY", PA_CENTER, 100, 0, PA_PRINT, PA_NO_EFFECT);
  Serial.println("MAX7219 Matrix Initialized Successfully");

  Serial.println("System Ready.\n");
}

void loop() {

  // ========== RFID CHECK ==========
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {

    Serial.print("Card UID: ");

    String uidString = "";

    for (byte i = 0; i < rfid.uid.size; i++) {
      Serial.print(rfid.uid.uidByte[i], HEX);
      uidString += String(rfid.uid.uidByte[i], HEX);
    }

    Serial.println();

    matrix.displayClear();
    matrix.displayText("CARD", PA_CENTER, 100, 0, PA_PRINT, PA_NO_EFFECT);

    delay(2000);

    rfid.PICC_HaltA();
  }

  matrix.displayAnimate();
}