# WeatherStation

Автономная метеостанция на базе Arduino Mega 2560 с передачей данных от Davis Vantage Pro2 через MQTT.

## Описание проекта

Проект предназначен для получения данных с метеостанции Davis Vantage Pro2, обработки LOOP-пакетов и передачи данных на MQTT-брокер через GSM-модем SIM800L.

Основная задача проекта — обеспечить автономную работу удалённой метеостанции в условиях нестабильного GSM-соединения.

Особенности:

- получение полного LOOP-пакета Davis;
- проверка целостности данных CRC16;
- буферизация данных при отсутствии связи;
- автоматическая отправка накопленных пакетов после восстановления соединения;
- контроль работы GSM-модуля;
- передача данных через MQTT.

---

# Аппаратная часть

## Используемые компоненты

- Arduino Mega 2560
- Davis Vantage Pro2
- Waveshare RS232 Board (SP3232)
- GSM-модем SIM800L
- MQTT-брокер

---

# Подключение

## Davis Vantage Pro2

Связь с метеостанцией осуществляется через интерфейс RS-232.

Между Arduino Mega 2560 и Davis Vantage Pro2 используется преобразователь уровней:

```
Waveshare RS232 Board (SP3232)
```

Arduino работает с преобразователем через аппаратный UART Serial3.


Подключение:

| Устройство | Контакт | Arduino Mega |
|---|---|---|
| Waveshare SP3232 | TXD | RX3 (Serial3) |
| Waveshare SP3232 | RXD | TX3 (Serial3) |
| Waveshare SP3232 | GND | GND |

Подключение к Davis Vantage Pro2 выполняется через RS-232 разъём преобразователя SP3232.

Скорость обмена:

```
9600 baud
```

Используемый UART:

```
Serial3
```
---

## SIM800L

Используется аппаратный UART Serial2 Arduino Mega.

| SIM800L | Arduino Mega |
|---|---|
| TX | RX2 (Serial2) |
| RX | TX2 (Serial2) |
| RST | D22 |
| GND | GND |

---

# Программная архитектура

Проект разделён на независимые модули:

```
meteo_r4

├── VantageManager
│   └── Работа с Davis Vantage Pro2
│
├── GsmManager
│   └── Управление SIM800L
│
├── MQTTManager
│   └── Работа с MQTT
│
├── PacketQueue
│   └── Буферизация полученных пакетов
│
└── CRC16
    └── Проверка целостности пакетов
```

---

# Поток данных

```
Davis Vantage Pro2

        |
        | RS-232
        |
        v

Waveshare RS232 Board (SP3232)

        |
        | UART TTL
        |
        v

Arduino Mega 2560 Serial3

        |
        v

VantageManager

        |
        v

CRC16 проверка

        |
        v

PacketQueue

        |
        v

Base64 кодирование

        |
        v

MQTT

        |
        v

Сервер
```

---

# Работа с Davis Vantage Pro2


Обмен данными выполняется согласно документации:

```
VantageSerialProtocolDocs_v261
```

Получается полный LOOP-пакет.

Размер пакета:

```
99 байт
```

Перед сохранением выполняется проверка CRC16.

При успешном получении:

```
DAVIS PACKET OK
Packet queued: 1/20
```

Пакет помещается в очередь и ожидает отправки.

---

# Очередь пакетов

Для защиты от потери данных используется буфер:

```
PacketQueue
```

При отсутствии GSM/MQTT связи:

- новые пакеты продолжают приниматься;
- пакеты сохраняются в памяти;
- после восстановления связи очередь отправляется последовательно.

Пример:

```
Queue: 5/20
```

означает, что накоплено 5 пакетов из доступных 20.

---

# MQTT

Перед отправкой данные преобразуются:

```
Davis LOOP packet
        |
        v
Base64
        |
        v
MQTT payload
```

Размер исходного пакета:

```
99 байт
```

Пример MQTT-топика:

```
meteo/state/loop1
```

---

# GSM

Используется модем:

```
SIM800L
```

Поддерживается:

- подключение к GPRS;
- MQTT через GSM;
- перезапуск модема через аппаратный вход RST;
- восстановление соединения.

RST SIM800L подключён:

```
SIM800L RST -> Arduino Mega D22
```

---

# Конфигурация

Секретные данные не хранятся в основном коде.

Используется отдельный файл:

```
Secrets.h
```

Пример:

```cpp
#pragma once

// Настройки MQTT брокера
constexpr char MQTT_CLIENT_ID[] = "your_client_id";
constexpr char MQTT_BROKER[] = "your_broker_host";
constexpr uint16_t MQTT_PORT = 1883;


// MQTT топики

// Топик для передачи данных метеостанции
constexpr char MQTT_TOPIC_LOOP[] = "meteo/state/loop1";

// Топик для входящих управляющих команд
constexpr char MQTT_TOPIC_CONTROL[] = "meteo/control";
```

Файл:

```
Secrets.h
```

должен быть добавлен в `.gitignore`.

Для публикации в GitHub используется шаблон:

```
Secrets.example.h
```

---

# Установка

Необходимые библиотеки:

- TinyGSM
- PubSubClient
- base64
- GyverWDT (опционально)

# Отладка

UART отладки:

```
115200 baud
```

Пример работы:

```
DAVIS PACKET OK
Packet queued: 1/20
PACKET READY
PACKET SENT AND REMOVED
```

Статистика:

```
---- STAT ----

Davis packets: 100
CRC errors: 0
Timeouts: 0
Lost packets: 0

Queue: 0/20

Send attempts: 100
Send success: 100
Send failed: 0
```

---

# Примечания

Скетч использует 25406 байт памяти устройства.
Глобальные переменные используют 3381 байт динамической памяти.

# Лицензия

MIT
