#include "MQTTManager.h"

MQTTManager::MQTTManager(
  GsmManager& gsm)
  : gsm(gsm), mqtt(gsm.client()) {}

void MQTTManager::begin() {
  mqtt.setServer(
    MQTT_BROKER,
    MQTT_PORT);
}

void MQTTManager::tick() {
  if (!gsm.connected()) {

    return;
  }

  if (mqtt.connected()) {
    mqtt.loop();

    return;
  }

  if (!mqtt.connected()) {
    if (
      millis() - reconnectTimer > MQTT_RECONNECT_PERIOD) {
      reconnectTimer = millis();
      connect();
    }
  }

  mqtt.loop();
}

void MQTTManager::connect() {

  DEBUG_PORT.println(
    F("MQTT connecting"));

  bool result = mqtt.connect(
    MQTT_CLIENT_ID);

  if (result) {
    DEBUG_PORT.println(
      F("MQTT connected"));

    mqtt.subscribe(
      MQTT_TOPIC_CONTROL);
  } else {
    DEBUG_PORT.print(
      F("MQTT failed state="));

    DEBUG_PORT.println(
      mqtt.state());
  }
}

bool MQTTManager::connected() {
  return mqtt.connected();
}

bool MQTTManager::publish(
  const char* topic,
  const char* payload) {
  if (!mqtt.connected()) {
    return false;
  }

  return mqtt.publish(
    topic,
    payload);
}