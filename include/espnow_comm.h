#ifndef ESPNOW_COMM_H
#define ESPNOW_COMM_H

#include <Arduino.h>

#ifdef ESP32
    #include <esp_now.h>
    #include <WiFi.h>
#else
    #include <espnow.h>
    #include <ESP8266WiFi.h>
#endif

#include <ArduinoJson.h>

// Max size of this struct is 250 bytes - ESP NOW buffer limit
struct DataPackage {
    char sensorType[16];  // z.B. "master", "satellite1"
    int lane_nr;
    unsigned long time_ms;
};

// Rundenmeldung an die Empfaenger (SlotReceiver). Jede Runde wird mehrfach
// gesendet (siehe processPendingBroadcast); seq zaehlt je Spur fortlaufend
// hoch, damit der Empfaenger Wiederholungen und verlorene Runden erkennt.
// Aeltere Empfaenger kennen nur die ersten 24 Bytes (ohne seq).
struct SendPackage {
    char sensorType[16];  // z.B. "master", "satellite1"
    int lane_nr;
    unsigned long time_ms;
    uint32_t seq;         // laufende Rundennummer je Spur (ab 1 nach dem Start)
};

// JSON-Paket für ESP-NOW (max 250 Bytes)
struct JsonPackage {
    char jsonData[250];
};

// Globale Datenpakete
extern DataPackage receivedData;
extern SendPackage sendData;
extern JsonPackage jsonPackage;

// Funktionen
void initEspNow();
void sendEspNowData(byte lane, unsigned long time, uint32_t seq);
void IRAM_ATTR broadcastEspNowData(byte lane, unsigned long time);
void processPendingBroadcast();

// Callback Funktionen (Signaturen unterscheiden sich zwischen ESP8266 und ESP32)
#ifdef ESP32
#include <esp_idf_version.h>
// Die Callback-Signaturen haben sich mit ESP-IDF 5.0 (Empfang) und 5.5 (Senden) geaendert
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void OnDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status);
#else
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);
#endif
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
void OnDataRecvFromSatellite(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len);
#else
void OnDataRecvFromSatellite(const uint8_t *mac_addr, const uint8_t *incomingData, int len);
#endif
#else
void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus);
void OnDataRecvFromSatellite(uint8_t *mac_addr, uint8_t *incomingData, uint8_t len);
#endif

// Hilfsfunktionen
bool compareMacAddress(uint8_t *left, uint8_t *right);

#endif // ESPNOW_COMM_H

