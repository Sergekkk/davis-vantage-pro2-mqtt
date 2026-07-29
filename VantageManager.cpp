#include "VantageManager.h"
#include "CRC16.h"

VantageManager::VantageManager(PacketQueue& packetQueue)
  : queue(packetQueue) {
  state = State::InitRxTest;

  packetIndex = 0;
  okIndex = 0;

  stateTimer = 0;
  requestTimer = 0;

  packetsCounter = 0;
  crcErrorCounter = 0;
  timeoutCounter = 0;
  lostPacketsCounter = 0;
}

void VantageManager::begin() {
  DAVIS_PORT.begin(DAVIS_BAUD);
  DEBUG_PORT.println(F("Davis started"));
}

void VantageManager::tick() {

  while (DAVIS_PORT.available()) {
    uint8_t c = DAVIS_PORT.read();

    switch (state) {

      case State::WaitRxTestOK:

      case State::WaitLampsOK:

        processCommandResponse(c);
        break;

      case State::WaitLoopAck:

        if (c == 0x06) {
          packetIndex = 0;
          stateTimer = millis();
          state = State::ReceivePacket;
        }

        break;

      case State::ReceivePacket:

        processLoopByte(c);
        break;

      default:

        break;
    }
  }

  switch (state) {

    case State::ReceivePacket:
      if (millis() - stateTimer > DAVIS_STATE_TIMEOUT) {
        DEBUG_PORT.println(F("RECEIVE TIMEOUT"));

        timeoutCounter++;
        state = State::Idle;
        packetIndex = 0;
      }

      break;

    case State::InitRxTest:

      sendCommand(DAVIS_CMD_RXTEST);
      okIndex = 0;
      state = State::WaitRxTestOK;
      stateTimer = millis();

      break;

    case State::WaitRxTestOK:

      if (millis() - stateTimer > DAVIS_STATE_TIMEOUT) {
        timeoutCounter++;
        state = State::InitRxTest;
      }

      break;

    case State::InitLamps:

      sendCommand(DAVIS_CMD_LAMPS);
      okIndex = 0;
      state = State::WaitLampsOK;
      stateTimer = millis();

      break;

    case State::WaitLampsOK:

      if (millis() - stateTimer > DAVIS_STATE_TIMEOUT) {
        timeoutCounter++;
        state = State::InitLamps;
      }

      break;

    case State::Idle:

      if (millis() - requestTimer >= DAVIS_REQUEST_PERIOD) {
        state = State::SendLoop;
      }

      break;




    case State::SendLoop:

      sendLoop();
      state = State::WaitLoopAck;
      stateTimer = millis();

      break;

    case State::WaitLoopAck:

      if (millis() - stateTimer > DAVIS_STATE_TIMEOUT) {
        timeoutCounter++;
        state = State::Idle;
        requestTimer = millis();
      }

      break;

    case State::ProcessPacket:

      if (checkCRC()) {
        packetsCounter++;
        DEBUG_PORT.println(F("DAVIS PACKET OK"));

        if (queue.push(packetBuffer)) {
          DEBUG_PORT.print(F("Packet queued: "));
          DEBUG_PORT.print(queue.size());
          DEBUG_PORT.print("/");
          DEBUG_PORT.println(queue.capacity());
        } else {
          lostPacketsCounter++;
          DEBUG_PORT.println(F("Packet queue FULL"));
        }
      } else {
        crcErrorCounter++;
        DEBUG_PORT.println(F("DAVIS CRC ERROR"));
      }

      state = State::Idle;
      requestTimer = millis();

      break;

    default:

      break;
  }
}

void VantageManager::sendCommand(const char* cmd) {
  LOG_VERBOSE_LN("DAVIS TX: ");

  for (uint8_t i = 0; cmd[i]; i++) {
    LOG_VERBOSE_VALUE(cmd[i], HEX);
    LOG_VERBOSE_VALUE(" ");
  }

  LOG_VERBOSE_LN("");
  LOG_VERBOSE_VALUE_LN(cmd);

  DAVIS_PORT.print(cmd);
}

void VantageManager::sendLoop() {

  DEBUG_PORT.println(F("LOOP 1 request"));

  DAVIS_PORT.print(DAVIS_CMD_LOOP);
}

void VantageManager::processCommandResponse(uint8_t c) {

  static uint8_t okState = 0;

  LOG_VERBOSE("DAVIS RX CMD: ");
  LOG_VERBOSE_VALUE(c, HEX);
  LOG_VERBOSE_VALUE(" ");

  if (c >= 32 && c < 127) {
    LOG_VERBOSE_VALUE_LN((char)c);
  } else {
    LOG_VERBOSE_LN(".");
  }

  switch (okState) {

    case 0:

      if (c == 'O') {
        okState = 1;
      }

      break;

    case 1:

      if (c == 'K') {
        DEBUG_PORT.println(F("DAVIS OK"));

        okState = 0;
        if (state == State::WaitRxTestOK) {
          state = State::InitLamps;
        } else if (state == State::WaitLampsOK) {
          state = State::Idle;
          requestTimer = millis();
        }
      } else {
        okState = 0;
      }

      break;
  }
}

void VantageManager::processLoopByte(uint8_t c) {

  if (packetIndex < DAVIS_PACKET_SIZE) {
    packetBuffer[packetIndex++] = c;
  }

  if (packetIndex == DAVIS_PACKET_SIZE) {
    state = State::ProcessPacket;
  }
}

bool VantageManager::checkCRC() {

  uint16_t crc = 0;
  for (uint8_t i = 0; i < DAVIS_PACKET_SIZE; i++) {
    crc = CRC16::update(crc, packetBuffer[i]);
  }

  return crc == 0;
}

uint32_t VantageManager::packetsReceived() {

  return packetsCounter;
}

uint32_t VantageManager::crcErrors() {

  return crcErrorCounter;
}

uint32_t VantageManager::timeouts() {

  return timeoutCounter;
}

bool VantageManager::getPacket(uint8_t* target) {
  return queue.peek(target);
}

uint32_t VantageManager::lostPackets() {
  return lostPacketsCounter;
}

bool VantageManager::removePacket() {
  uint8_t dummy[DAVIS_PACKET_SIZE];

  return queue.pop(dummy);
}

bool VantageManager::busy() {
  return state == State::SendLoop || state == State::WaitLoopAck || state == State::ReceivePacket;
}