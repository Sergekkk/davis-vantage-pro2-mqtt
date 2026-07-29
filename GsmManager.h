#ifndef GSM_MANAGER_H
#define GSM_MANAGER_H

#include <Arduino.h>
#include "Config.h"
#include <TinyGsmClient.h>

enum class GsmState {
  IDLE,
  RESTART_MODEM,
  CONNECT_GPRS,
  ONLINE,
  ERROR
};

class GsmManager {

public:

  GsmManager();

  void begin();
  void tick();
  bool connected();
  void restartModem();

  TinyGsmClient& client();

private:

  uint32_t stateTimer = 0;

  TinyGsm modem;
  TinyGsmClient gsmClient;
  GsmState state = GsmState::IDLE;

  void setState(GsmState newState);
  void connectGPRS();
};

#endif