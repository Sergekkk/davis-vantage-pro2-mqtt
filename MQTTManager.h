#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>
#include <PubSubClient.h>

#include "Config.h"
#include "GsmManager.h"

class MQTTManager {

public:

  MQTTManager(
    GsmManager& gsm);

  void begin();
  void tick();
  bool connected();
  bool publish(
    const char* topic,
    const char* payload);

private:

  GsmManager& gsm;
  PubSubClient mqtt;
  uint32_t reconnectTimer = 0;

  void connect();
};

#endif