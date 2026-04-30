#include <SPI.h>
#include <MFRC522.h>

// Definim els pins per al RC522 amb els teus valors
#define RST_PIN  7
#define SS_PIN   39

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup()
{
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("");
  Serial.println("=================================");
  Serial.println("   LECTOR DE CONTINGUT RFID");
  Serial.println("=================================");
  
  SPI.begin(36, 37, 35, 39);
  mfrc522.PCD_Init();
  
  Serial.println("✅ Modul RFID llest");
  Serial.println("   Acosta una targeta al lector");
  Serial.println("=================================\n");
}

void loop()
{
  if ( ! mfrc522.PICC_IsNewCardPresent()) {
    delay(50);
    return;
  }
  
  if ( ! mfrc522.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }
  
  Serial.println("=================================");
  Serial.print("📇 UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    if (i < mfrc522.uid.size - 1) Serial.print(":");
  }
  Serial.println();
  
  MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
  Serial.print("🏷️  Tipus: ");
  Serial.println(mfrc522.PICC_GetTypeName(piccType));
  
  Serial.println("\n📖 CONTINGUT (només blocs llegibles):");
  Serial.println("---------------------------------------");
  
  // NOMÉS llegim els primers 16 blocs (on normalment hi ha dades)
  // I saltem els blocs 3, 7, 11, 15 (sector trailer)
  for (int bloque = 0; bloque < 16; bloque++) {
    
    // Saltem els blocs de sector trailer (cada 4 blocs, el tercer)
    if ((bloque % 4) == 3) {
      continue;  // Simplement els saltem, no mostrem error
    }
    
    byte buffer[18];
    byte tamany = sizeof(buffer);
    
    MFRC522::StatusCode status = mfrc522.MIFARE_Read(bloque, buffer, &tamany);
    
    if (status == MFRC522::STATUS_OK) {
      Serial.print("Bloc ");
      if (bloque < 10) Serial.print(" ");
      Serial.print(bloque);
      Serial.print(": ");
      
      for (byte i = 0; i < 16; i++) {
        if (buffer[i] < 0x10) Serial.print("0");
        Serial.print(buffer[i], HEX);
        Serial.print(" ");
        if (i == 7) Serial.print(" ");
      }
      
      Serial.print(" | ");
      for (byte i = 0; i < 16; i++) {
        if (buffer[i] >= 32 && buffer[i] <= 126) {
          Serial.print((char)buffer[i]);
        } else {
          Serial.print(".");
        }
      }
      Serial.println();
    }
    // Si no es pot llegir, simplement no mostrem res
  }
  
  Serial.println("=================================\n");
  
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  
  delay(2000);
}