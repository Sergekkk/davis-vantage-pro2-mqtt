#include "GsmManager.h"

GsmManager::GsmManager()
  : modem(GSM_PORT), gsmClient(modem) {}

void GsmManager::begin() {

  DEBUG_PORT.println(
    F("GSM begin"));

  GSM_PORT.begin(
    MODEM_BAUD);

  pinMode(
    SIM800_RST_PIN,
    OUTPUT);

  digitalWrite(
    SIM800_RST_PIN,
    HIGH);

  setState(
    GsmState::RESTART_MODEM);
}

void GsmManager::tick() {

  switch (state) {

    case GsmState::RESTART_MODEM:

      restartModem();

      break;

    case GsmState::CONNECT_GPRS:

      connectGPRS();

      break;

    case GsmState::ONLINE:

      if (
        !modem.isGprsConnected()) {
        DEBUG_PORT.println(
          F("GPRS lost"));
        setState(
          GsmState::ERROR);
      }

      break;

    case GsmState::ERROR:

      if (
        millis() - stateTimer > GSM_RECONNECT_TIMEOUT) {
        setState(
          GsmState::RESTART_MODEM);
      }

      break;

    default:

      break;
  }
}

void GsmManager::restartModem() {

  DEBUG_PORT.println(F("Restart modem"));

  digitalWrite(SIM800_RST_PIN, LOW);
  delay(500);
  digitalWrite(SIM800_RST_PIN, HIGH);

  if (
    modem.restart()) {
    DEBUG_PORT.println(
      F("Modem OK"));
    DEBUG_PORT.print(
      F("Modem info: "));
    DEBUG_PORT.println(
      modem.getModemInfo());

    setState(
      GsmState::CONNECT_GPRS);
  } else {
    DEBUG_PORT.println(F("Modem restart failed"));
    setState(GsmState::ERROR);
  }
}

void GsmManager::connectGPRS() {

  DEBUG_PORT.println(
    F("Connecting GPRS"));
  if (
    modem.gprsConnect(
      GSM_APN,
      GSM_USER,
      GSM_PASS)) {

    DEBUG_PORT.println(
      F("GPRS connected"));

    setState(
      GsmState::ONLINE);

  } else {

    DEBUG_PORT.println(
      F("GPRS failed"));

    setState(
      GsmState::ERROR);
  }
}

void GsmManager::setState(
  GsmState newState) {
  state = newState;
  stateTimer = millis();
}

bool GsmManager::connected() {
  return state == GsmState::ONLINE;
}

TinyGsmClient& GsmManager::client() {
  return gsmClient;
}