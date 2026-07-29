#ifndef PACKET_QUEUE_H
#define PACKET_QUEUE_H

#include <Arduino.h>
#include "Config.h"

class PacketQueue {
public:

  PacketQueue();

  bool push(const uint8_t* packet);
  bool pop(uint8_t* packet);
  bool peek(uint8_t* packet);
  bool empty() const;
  bool full() const;
  uint8_t size() const;
  uint8_t capacity() const;

private:

  uint8_t buffer[PACKET_QUEUE_SIZE][DAVIS_PACKET_SIZE];

  uint8_t head;
  uint8_t tail;
  uint8_t count;
};

#endif