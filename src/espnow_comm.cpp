#include "espnow_comm.h"
#include "config.h"
#include "lane_data.h"

// Globale Datenpakete
DataPackage receivedData;
SendPackage sendData;
JsonPackage jsonPackage;

// Broadcast Queue - ein Eintrag pro Lane, damit sich gleichzeitige Durchfahrten nicht ueberschreiben.
// Broadcasts werden nicht bestaetigt und nicht wiederholt. Beim Empfaenger
// (ESP32 mit BLE) teilen sich WLAN und BLE die Antenne, einzelne Pakete gehen
// dort verloren, wenn gerade BLE funkt. Deshalb jede Runde mehrfach senden,
// gestaffelt ueber knapp eine Sekunde, damit nicht alle Kopien in dieselbe
// BLE-Phase fallen. Die letzte Kopie muss vor der naechsten Durchfahrt
// derselben Spur raus sein (Entprellung 1 s, MIN_RUNDEN_ZEIT).
static const unsigned long SEND_OFFSETS_MS[] = {0, 50, 150, 300, 550, 900};
static const int SEND_COUNT = sizeof(SEND_OFFSETS_MS) / sizeof(SEND_OFFSETS_MS[0]);

struct BroadcastQueue {
    volatile unsigned long time;
    volatile unsigned long queuedAt;  // millis() der Durchfahrt
    volatile uint32_t seq;
    volatile bool pending;
    int attempts;
    int failed;                       // esp_now_send() lieferte einen Fehler
} broadcastQueue[2];

// Laufende Rundennummer je Spur (wird nur in der ISR hochgezaehlt)
static volatile uint32_t laneSeq[2] = {0, 0};

//////////////////////////////////////////////////////////////////////////////////////////

void initEspNow() {
    Serial.println("Initialisiere ESP-NOW...");

#ifdef ESP32
    // ESP32 ESP-NOW Init
    if (esp_now_init() != ESP_OK) {
        Serial.println("ESP-NOW Init fehlgeschlagen!");
        return;
    }

    // Register callbacks
    esp_now_register_send_cb(OnDataSent);
    esp_now_register_recv_cb(OnDataRecvFromSatellite);

    // Peer hinzufügen (Broadcast)
    esp_now_peer_info_t peerInfo = {};
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;
    peerInfo.encrypt = false;

    if (esp_now_add_peer(&peerInfo) != ESP_OK) {
        Serial.println("Fehler beim Hinzufügen des Broadcast-Peers");
        return;
    }

#else
    // ESP8266 ESP-NOW Init
    if (esp_now_init() != 0) {
        Serial.println("ESP-NOW Init fehlgeschlagen!");
        return;
    }

    // Set role
    esp_now_set_self_role(ESP_NOW_ROLE_COMBO);

    // Register callbacks
    esp_now_register_send_cb(OnDataSent);
    esp_now_register_recv_cb(OnDataRecvFromSatellite);

    // Peer hinzufügen (Broadcast)
    esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_COMBO, 1, NULL, 0);
#endif

    Serial.println("ESP-NOW erfolgreich initialisiert");
    Serial.printf("ESP-NOW WiFi Kanal: %d\n", WiFi.channel());

    // Broadcast Queue initialisieren
    for (auto &q : broadcastQueue) {
        q.pending = false;
        q.attempts = 0;
        q.failed = 0;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////

void sendEspNowData(byte lane, unsigned long time, uint32_t seq) {
    strcpy(sendData.sensorType, "master");
    sendData.lane_nr = lane;
    sendData.time_ms = time;
    sendData.seq = seq;

#ifdef ESP32
    esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&sendData, sizeof(sendData));
#else
    int result = esp_now_send(broadcastAddress, (uint8_t *)&sendData, sizeof(sendData));
#endif

    if (result != 0) {
        Serial.printf("ESP-NOW Senden fehlgeschlagen: Lane %d, Runde %lu, Fehler %d\n",
                      lane, (unsigned long)seq, (int)result);
        broadcastQueue[lane - 1].failed++;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////

// Wird aus der ISR aufgerufen - daher kein Serial-Output hier
void IRAM_ATTR broadcastEspNowData(byte lane, unsigned long time) {
    if (lane < 1 || lane > 2) return;

    // In Queue einreihen fuer mehrfaches Senden (siehe SEND_OFFSETS_MS)
    BroadcastQueue &q = broadcastQueue[lane - 1];
    q.pending = false;   // waehrend des Umschreibens nicht senden
    q.time = time;
    q.seq = ++laneSeq[lane - 1];
    q.queuedAt = millis();
    q.attempts = 0;
    q.failed = 0;
    q.pending = true;
}

//////////////////////////////////////////////////////////////////////////////////////////

void processPendingBroadcast() {
    unsigned long now = millis();

    for (byte i = 0; i < 2; i++) {
        BroadcastQueue &q = broadcastQueue[i];
        if (!q.pending) continue;

        if (q.attempts >= SEND_COUNT) {
            q.pending = false;
            Serial.printf("ESP-NOW Lane %d Runde %lu (%lu ms): %d/%d gesendet\n",
                          i + 1, (unsigned long)q.seq, q.time,
                          SEND_COUNT - q.failed, SEND_COUNT);
            continue;
        }

        // Naechste Kopie erst zu ihrem Zeitpunkt nach der Durchfahrt
        if (now - q.queuedAt < SEND_OFFSETS_MS[q.attempts]) continue;

        sendEspNowData(i + 1, q.time, q.seq);
        q.attempts++;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////
// Callback Funktionen
//////////////////////////////////////////////////////////////////////////////////////////

#ifdef ESP32
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void OnDataSent(const wifi_tx_info_t *, esp_now_send_status_t status) {
#else
void OnDataSent(const uint8_t *, esp_now_send_status_t status) {
#endif
    // Bei Broadcasts gibt es keine Bestaetigung - "Success" heisst nur
    // "ausgesendet". Daher nur Fehler melden.
    if (status != ESP_NOW_SEND_SUCCESS) Serial.println("ESP-NOW Send Status: Fail");
}

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
void OnDataRecvFromSatellite(const esp_now_recv_info_t *info, const uint8_t *incomingData, int len) {
    const uint8_t *mac_addr = info->src_addr;
#else
void OnDataRecvFromSatellite(const uint8_t *mac_addr, const uint8_t *incomingData, int len) {
#endif
    memcpy(&receivedData, incomingData, sizeof(receivedData));
    memcpy(receivedFrom, mac_addr, 6);

    Serial.printf("ESP-NOW Daten empfangen von Satellite: Lane %d, Zeit %lu ms\n",
                  receivedData.lane_nr, receivedData.time_ms);

    // Daten an entsprechende Lane weiterleiten
    if (receivedData.lane_nr == 1) {
        lane1.recordLapPart(receivedData.time_ms);
    } else if (receivedData.lane_nr == 2) {
        lane2.recordLapPart(receivedData.time_ms);
    }
}

#else
void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
    // Bei Broadcasts gibt es keine Bestaetigung - nur Fehler melden.
    if (sendStatus != 0) Serial.println("ESP-NOW Send Status: Fail");
}

void OnDataRecvFromSatellite(uint8_t *mac_addr, uint8_t *incomingData, uint8_t len) {
    memcpy(&receivedData, incomingData, sizeof(receivedData));
    memcpy(receivedFrom, mac_addr, 6);

    Serial.printf("ESP-NOW Daten empfangen von Satellite: Lane %d, Zeit %lu ms\n",
                  receivedData.lane_nr, receivedData.time_ms);

    // Daten an entsprechende Lane weiterleiten
    if (receivedData.lane_nr == 1) {
        lane1.recordLapPart(receivedData.time_ms);
    } else if (receivedData.lane_nr == 2) {
        lane2.recordLapPart(receivedData.time_ms);
    }
}
#endif

//////////////////////////////////////////////////////////////////////////////////////////
// Hilfsfunktionen
//////////////////////////////////////////////////////////////////////////////////////////

bool compareMacAddress(uint8_t *left, uint8_t *right) {
    for (int i = 0; i < 6; i++) {
        if (left[i] != right[i]) return false;
    }
    return true;
}
