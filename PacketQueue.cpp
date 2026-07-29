#include "PacketQueue.h"
#include <string.h>


PacketQueue::PacketQueue() {
  head = 0;
  tail = 0;
  count = 0;
}


bool PacketQueue::push(const uint8_t* packet) {
  if (full()) {
    return false;
  }

  memcpy(
    buffer[head],
    packet,
    DAVIS_PACKET_SIZE);

  head++;

  if (head >= PACKET_QUEUE_SIZE) {
    head = 0;
  }

  count++;

  return true;
}


bool PacketQueue::pop(uint8_t* packet) {
  if (empty()) {
    return false;
  }

  memcpy(
    packet,
    buffer[tail],
    DAVIS_PACKET_SIZE);

  tail++;

  if (tail >= PACKET_QUEUE_SIZE) {
    tail = 0;
  }

  count--;

  return true;
}

bool PacketQueue::peek(uint8_t* packet) {
  if (empty()) {
    return false;
  }

  memcpy(
    packet,
    buffer[tail],
    DAVIS_PACKET_SIZE);

  return true;
}

bool PacketQueue::empty() const {
  return count == 0;
}


bool PacketQueue::full() const {
  return count >= PACKET_QUEUE_SIZE;
}


uint8_t PacketQueue::size() const {
  return count;
}


uint8_t PacketQueue::capacity() const {
  return PACKET_QUEUE_SIZE;
}