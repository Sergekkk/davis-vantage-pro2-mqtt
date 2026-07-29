#ifndef CONFIG_H
#define CONFIG_H

// =====================================================
// Firmware
// =====================================================

#define FW_NAME "WeatherStation"
#define FW_VERSION "2.0.2"

// =====================================================
// Hardware
// =====================================================

constexpr uint8_t LED_PIN = 13;
constexpr uint8_t SIM800_RST_PIN = 22;

// =====================================================
// UART
// =====================================================

#define DEBUG_PORT Serial
#define GSM_PORT Serial2
#define DAVIS_PORT Serial3

constexpr uint32_t DEBUG_BAUD = 115200UL;
constexpr uint32_t MODEM_BAUD = 9600UL;
constexpr uint32_t DAVIS_BAUD = 9600UL;

// =====================================================
// Packet Queue
// =====================================================

constexpr uint8_t PACKET_QUEUE_SIZE = 20;
constexpr uint8_t BASE64_BUFFER_SIZE = 136;

// =====================================================
// Davis
// =====================================================

constexpr uint8_t DAVIS_PACKET_SIZE = 99;
constexpr uint32_t DAVIS_REQUEST_PERIOD = 30000UL;
constexpr uint8_t DAVIS_ACK = 0x06;

constexpr char DAVIS_CMD_RXTEST[] = "RXTEST\r";
constexpr char DAVIS_CMD_LOOP[] = "LOOP 1\r";
constexpr char DAVIS_CMD_LAMPS[] = "LAMPS 1\r";
constexpr char DAVIS_OK_RESPONSE[] = "OK\r\n";

constexpr uint32_t DAVIS_ACK_TIMEOUT = 1000UL;
constexpr uint32_t DAVIS_PACKET_TIMEOUT = 2000UL;
constexpr uint32_t DAVIS_STATE_TIMEOUT = 5000UL;

// =====================================================
// TinyGSM
// =====================================================

#define TINY_GSM_MODEM_SIM800
#define TINY_GSM_DEBUG Serial
#define TINY_GSM_YIELD() \
  { delay(2); }

constexpr uint32_t GSM_RESTART_TIMEOUT = 10000UL;
constexpr uint32_t GSM_CONNECT_TIMEOUT = 30000UL;
constexpr uint32_t GSM_RECONNECT_TIMEOUT = 10000UL;

constexpr char GSM_APN[] = "internet";
constexpr char GSM_USER[] = "gdata";
constexpr char GSM_PASS[] = "gdata";


// =====================================================
// MQTT
// =====================================================

#include "Secrets.h"

constexpr uint32_t MQTT_RECONNECT_PERIOD = 10000UL;

// =====================================================
// STATISTICS
// =====================================================

constexpr uint32_t STAT_INTERVAL = 60000UL;

// =========================
// Debug
// =========================

// 0 - без логов
// 1 - только важные события
// 2 - подробный вывод
#define DEBUG_LEVEL 1


#if DEBUG_LEVEL >= 1
#define LOG(x) DEBUG_PORT.print(F(x))
#define LOG_LN(x) DEBUG_PORT.println(F(x))
#define LOG_VALUE(...) DEBUG_PORT.print(__VA_ARGS__)
#define LOG_VALUE_LN(...) DEBUG_PORT.println(__VA_ARGS__)
#else
#define LOG(x)
#define LOG_LN(v)
#define LOG_VALUE(...)
#define LOG_VALUE_LN(...)
#endif


#if DEBUG_LEVEL >= 2
#define LOG_VERBOSE(x) DEBUG_PORT.print(F(x))
#define LOG_VERBOSE_LN(x) DEBUG_PORT.println(F(x))
#define LOG_VERBOSE_VALUE(...) DEBUG_PORT.print(__VA_ARGS__)
#define LOG_VERBOSE_VALUE_LN(...) DEBUG_PORT.println(__VA_ARGS__)
#else
#define LOG_VERBOSE(x)
#define LOG_VERBOSE_LN(x)
#define LOG_VERBOSE_VALUE(...)
#define LOG_VERBOSE_VALUE_LN(...)
#endif


#endif