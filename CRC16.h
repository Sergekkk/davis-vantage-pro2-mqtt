#ifndef CRC16_H
#define CRC16_H

#include <Arduino.h>

class CRC16 {
public:
  static bool check(const uint8_t* data, uint16_t length);

public:
  static uint16_t update(uint16_t crc, uint8_t data);
};

#endif