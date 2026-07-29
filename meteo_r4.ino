#include "Config.h"

#include "PacketQueue.h"
#include "VantageManager.h"
#include "GsmManager.h"
#include "MQTTManager.h"
#include <base64.hpp>

#include <GyverWDT.h>

PacketQueue packetQueue;
VantageManager vantage(packetQueue);
GsmManager gsm;
MQTTManager mqtt(gsm);

uint32_t statTimer = 0;

uint32_t sendAttempts = 0;
uint32_t sendSuccess = 0;
uint32_t sendFailed = 0;

uint32_t lastMqttSuccess = 0;

uint8_t currentPacket[DAVIS_PACKET_SIZE];

void setup() {

  Watchdog.enable(INTERRUPT_RESET_MODE, WDT_PRESCALER_1024);
  pinMode(LED_PIN, OUTPUT);
  DEBUG_PORT.begin(DEBUG_BAUD);

  DEBUG_PORT.println();
  DEBUG_PORT.println(F("======================"));
  DEBUG_PORT.println(FW_NAME);
  DEBUG_PORT.print(F("Version: "));
  DEBUG_PORT.println(FW_VERSION);
  DEBUG_PORT.println(F("======================"));

  vantage.begin();
  gsm.begin();
  mqtt.begin();
}

void loop() {
  Watchdog.reset();
  vantage.tick();

  if (!vantage.busy()) {
    gsm.tick();
    mqtt.tick();
  }

  if (mqtt.connected()) {
    if (packetQueue.peek(currentPacket)) {
      DEBUG_PORT.println(F("PACKET READY"));

      unsigned char base64_text[BASE64_BUFFER_SIZE];
      encode_base64(currentPacket, DAVIS_PACKET_SIZE, base64_text);

      if (
        mqtt.publish(
          MQTT_TOPIC_LOOP,
          (char*)base64_text)) {

        packetQueue.pop(currentPacket);
        sendSuccess++;
        lastMqttSuccess = millis();

        DEBUG_PORT.println(F("PACKET SENT AND REMOVED"));
      } else {

        sendFailed++;

        DEBUG_PORT.println(F("MQTT SEND FAILED"));
      }
      sendAttempts++;
    }
  }

  if (packetQueue.size() > 0 && millis() - lastMqttSuccess > GSM_CONNECT_TIMEOUT) {
    DEBUG_PORT.println(
      F("GSM WATCHDOG: NO MQTT DATA"));

    gsm.restartModem();

    lastMqttSuccess = millis();
  }

  if (
    millis() - statTimer >= STAT_INTERVAL) {
    statTimer = millis();

    DEBUG_PORT.println();
    DEBUG_PORT.println(F("---- STAT ----"));
    DEBUG_PORT.print(F("Davis packets: "));
    DEBUG_PORT.println(vantage.packetsReceived());
    DEBUG_PORT.print(F("CRC errors: "));
    DEBUG_PORT.println(vantage.crcErrors());
    DEBUG_PORT.print(F("Timeouts: "));
    DEBUG_PORT.println(vantage.timeouts());
    DEBUG_PORT.print(F("Lost packets: "));
    DEBUG_PORT.println(vantage.lostPackets());
    DEBUG_PORT.print(F("Queue: "));
    DEBUG_PORT.print(packetQueue.size());
    DEBUG_PORT.print("/");
    DEBUG_PORT.println(packetQueue.capacity());
    DEBUG_PORT.print(F("Send attempts: "));
    DEBUG_PORT.println(sendAttempts);
    DEBUG_PORT.print(F("Send success: "));
    DEBUG_PORT.println(sendSuccess);
    DEBUG_PORT.print(F("Send failed: "));
    DEBUG_PORT.println(sendFailed);
    DEBUG_PORT.println();
  }
}

ISR(WATCHDOG) {
  Watchdog.enable(INTERRUPT_RESET_MODE, WDT_PRESCALER_1024);
}