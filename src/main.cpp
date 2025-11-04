#include <SPI.h>
#include <MFRC522.h>

/**
* @file main.cpp
* @brief Demo for NFC cloning attack
* @author totoluto
* @date 27.10.2025
* @version 1.0
* 
* @details
*  This project is a small demo for the NFC cloning attack. It reads an NFC and checks against a database (just an array).
*  It should demonstrate what the attack vectors of NFC Technologies are.
**/

const int SS_PIN = 10;
const int RST_PIN = 9;
const int BUTTON_PIN = 2;
const int LED_PIN = 8;

MFRC522 nfcReader(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key defaultKey;
MFRC522::MIFARE_Key otherKey;

String getUID(MFRC522::Uid *uid);
void handleButton();
void handleSerial();
bool authenticateNFC();
void handleUIDRead();

bool checkMode = false;

void setup() {
  Serial.begin(9600);

  SPI.begin();
  nfcReader.PCD_Init();

  for (byte i = 0; i < 6; i++) defaultKey.keyByte[i] = 0xFF;

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  handleButton();
  handleSerial();

  if (!nfcReader.PICC_IsNewCardPresent() || !nfcReader.PICC_ReadCardSerial()) {
    return;
  }

  bool authCheck = authenticateNFC();
  handleUIDRead();

  if (checkMode) {
    Serial.println(authCheck ? String("auth.success") : String("auth.failed"));
  }

  nfcReader.PICC_HaltA();
  nfcReader.PCD_StopCrypto1();
}

String getUID(MFRC522::Uid *uid) {
  String uidStr = "";
  for (byte i = 0; i < uid->size; i++) {
    if (uid->uidByte[i] < 0x10) uidStr += "0";
    uidStr += String(uid->uidByte[i], HEX);
  }
  uidStr.toUpperCase();
  return uidStr;
}

void handleSerial() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    
    if (command == "getRFIDMode") {
      Serial.println(String("checkMode.") + (checkMode ? "auth" : "non-auth"));
    }
  }
}

void handleButton() {
  static bool lastButtonState = HIGH;
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    checkMode = !checkMode;
    digitalWrite(LED_PIN, checkMode ? HIGH : LOW);
    
    Serial.println(String("checkMode.") + (checkMode ? "auth" : "non-auth"));
    delay(50);
  }

  lastButtonState = buttonState;
}

bool authenticateNFC() {
  bool authState = true;
  for (byte sector = 0; sector < 16; sector++) {
    byte block = sector * 4;
    MFRC522::StatusCode status = nfcReader.PCD_Authenticate(
      MFRC522::PICC_CMD_MF_AUTH_KEY_A, block, &defaultKey, &(nfcReader.uid));
    
    if (status != MFRC522::STATUS_OK) {
      authState = false;
      break;
    }
  }

  return authState;
}

void handleUIDRead() {
  String uidString = getUID(&nfcReader.uid);
  Serial.println(String("uid.") + uidString);
}