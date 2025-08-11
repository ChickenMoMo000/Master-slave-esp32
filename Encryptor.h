#ifndef ENCRYPTOR_H
#define ENCRYPTOR_H

#include <Arduino.h>
#include <AES.h>
const byte AES_KEY[16] = {
  0x10, 0x20, 0x30, 0x40,
  0x50, 0x60, 0x70, 0x80,
  0x90, 0xA0, 0xB0, 0xC0,
  0xD0, 0xE0, 0xF0, 0x01
};


void padTo16(const char* input, byte* output) {
  size_t len = strlen(input);
  for (int i = 0; i < 16; i++) {
    output[i] = (i < len) ? input[i] : 0x00;
  }
}


String encryptMessage(String message) {
  byte plain[16];
  byte encrypted[16];
  AES128 aes;

  padTo16(message.c_str(), plain);
  aes.setKey(AES_KEY, sizeof(AES_KEY));
  aes.encryptBlock(encrypted, plain);

  String hexOutput = "";
  for (int i = 0; i < 16; i++) {
    if (encrypted[i] < 16) hexOutput += "0";
    hexOutput += String(encrypted[i], HEX);
  }

  return hexOutput;
}

#endif
