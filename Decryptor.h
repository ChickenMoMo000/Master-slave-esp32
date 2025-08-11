#ifndef DECRYPTOR_H
#define DECRYPTOR_H

#include <Arduino.h>
#include <AES.h>
const byte AES_KEY[16] = {
  0x10, 0x20, 0x30, 0x40,
  0x50, 0x60, 0x70, 0x80,
  0x90, 0xA0, 0xB0, 0xC0,
  0xD0, 0xE0, 0xF0, 0x01
};
String decryptMessage(String encryptedHex) {
  byte encrypted[16];
  byte decrypted[16];
  AES128 aes;

  for (int i = 0; i < 16; i++) {
    encrypted[i] = strtol(encryptedHex.substring(i * 2, i * 2 + 2).c_str(), NULL, 16);
  }

  aes.setKey(AES_KEY, sizeof(AES_KEY));
  aes.decryptBlock(decrypted, encrypted);

  String decryptedMessage = "";
  for (int i = 0; i < 16; i++) {
    if (decrypted[i] != 0x00) { 
      decryptedMessage += (char)decrypted[i];
    }
  }

  return decryptedMessage;
}

#endif
