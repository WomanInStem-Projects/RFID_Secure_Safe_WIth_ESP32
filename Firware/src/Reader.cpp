#include "Reader.h"
#include <SPI.h>
#include <MFRC522.h>

static MFRC522 reader(config::selectPin, config::resetPin);

// Start the reader and check that it responds.
bool beginReader() {
  SPI.begin(config::sck, config::miso, config::mosi, config::selectPin);
  reader.PCD_Init();
  byte version = reader.PCD_ReadRegister(MFRC522::VersionReg);
  // A reply of all zeros or all ones usually means the reader is not connected properly.
  return version != 0 && version != 0xff;
}

// Check once for a new card. If there is no readable card, let the main loop keep going.
bool pollCard(Card& card) {
  if (!reader.PICC_IsNewCardPresent() || !reader.PICC_ReadCardSerial()) return false;
  const byte size = reader.uid.size;
  // Tell this card to stay quiet so one tap does not count over and over.
  reader.PICC_HaltA();
  // Only copy a card ID if it has data and fits in the space we set aside.
  if (!size || size > sizeof card.data) return false;
  card.size = size;
  memcpy(card.data, reader.uid.uidByte, size);
  return true;
}
