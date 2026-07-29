#ifndef VANTAGE_MANAGER_H
#define VANTAGE_MANAGER_H

#include <Arduino.h>
#include "Config.h"
#include "PacketQueue.h"

class VantageManager {

public:

  VantageManager(PacketQueue& packetQueue);
  void begin();
  void tick();
  bool busy();
  bool getPacket(uint8_t* target);
  uint32_t packetsReceived();
  uint32_t crcErrors();
  uint32_t timeouts();
  uint32_t lostPackets();
  bool removePacket();

private:

  enum class State : uint8_t {
    InitRxTest,
    WaitRxTestOK,
    InitLamps,
    WaitLampsOK,
    Idle,
    SendLoop,
    WaitLoopAck,
    ReceivePacket,
    ProcessPacket
  };

  State state;

  uint8_t packetBuffer[DAVIS_PACKET_SIZE];
  uint8_t packetIndex;
  uint8_t okBuffer[4];
  uint8_t okIndex;
  uint32_t stateTimer;
  uint32_t requestTimer;
  uint32_t packetsCounter;
  uint32_t crcErrorCounter;
  uint32_t timeoutCounter;
  uint32_t lostPacketsCounter;

  PacketQueue& queue;

  void sendCommand(const char* cmd);
  void sendLoop();
  void processCommandResponse(uint8_t c);
  void processLoopByte(uint8_t c);
  bool checkCRC();
};

#endif