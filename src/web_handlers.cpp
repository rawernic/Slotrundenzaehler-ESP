#include "web_handlers.h"
#include "html_content.h"
#include "bg_image.h"
#include "lane_data.h"
#include "config.h"
#include <ArduinoJson.h>

#ifdef ESP32
    #include <WiFi.h>
    #include <AsyncTCP.h>
    #include <ESPmDNS.h>
#else
    #include <ESP8266WiFi.h>
    #include <ESPAsyncTCP.h>
    #include <ESP8266mDNS.h>
#endif

// Webserver Instanz
AsyncWebServer server(80);

// JSON Buffer
static StaticJsonDocument<2000> jsonDocument;
static char buffer[2000];

//////////////////////////////////////////////////////////////////////////////////////////

void connectWiFi() {
    Serial.println("=== WiFi Verbindung starten ===");

    // Gespeicherte Konfiguration laden
    bool hasConfig = loadWiFiConfig();

    if (hasConfig && savedSSID.length() > 0) {
        Serial.printf("Gespeicherte WiFi-Daten gefunden: %s\n", savedSSID.c_str());

        // Versuche mit gespeicherten Daten zu verbinden
        if (tryConnectWiFi(savedSSID.c_str(), savedPassword.c_str(), 10)) {
            // Erfolgreich verbunden
            WiFi.mode(WIFI_AP_STA); // Bleibt im AP+STA Modus für Konfiguration

            Serial.println("\n✓ WiFi erfolgreich verbunden");
            Serial.print("IP Adresse: ");
            Serial.println(WiFi.localIP());
            Serial.print("Wi-Fi Channel: ");
            Serial.println(WiFi.channel());
            Serial.print("MAC Address: ");
            Serial.println(WiFi.macAddress());

            // mDNS starten
            if (MDNS.begin("rundenzaehler")) {
                Serial.println("mDNS gestartet: http://rundenzaehler.local");
                MDNS.addService("http", "tcp", 80);
            } else {
                Serial.println("Fehler beim Starten von mDNS");
            }

            return;
        } else {
            Serial.println("⚠ Verbindung mit gespeicherten Daten fehlgeschlagen");
        }
    } else {
        Serial.println("ℹ Keine gespeicherten WiFi-Daten gefunden");
    }

    // Fallback: Versuche mit Standard-Credentials
    Serial.println("Versuche Verbindung mit Standard-Credentials...");
    if (tryConnectWiFi(WIFI_SSID, WIFI_PASSWORD, 10)) {
        WiFi.mode(WIFI_AP_STA);

        Serial.println("\n✓ WiFi verbunden (Standard-Credentials)");
        Serial.print("IP Adresse: ");
        Serial.println(WiFi.localIP());

        // mDNS starten
        if (MDNS.begin("rundenzaehler")) {
            Serial.println("mDNS gestartet: http://rundenzaehler.local");
            MDNS.addService("http", "tcp", 80);
        }

        return;
    }

    // Kein WiFi funktioniert - Starte Config Portal
    Serial.println("\n⚠ Keine WiFi-Verbindung möglich!");
    Serial.println("→ Starte Konfigurations-Portal");
    startConfigPortal();
}

//////////////////////////////////////////////////////////////////////////////////////////

void updateMDNS() {
#ifndef ESP32
    // mDNS update nur für ESP8266 notwendig
    MDNS.update();
#endif
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleRoot(AsyncWebServerRequest *request) {
    request->send_P(200, "text/html", MAIN_PAGE);
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleResetLanes(AsyncWebServerRequest *request) {
    lane1.reset();
    lane2.reset();
    raceStatus.reset();

    request->send(200, "text/plane", "play_circle");
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleZielRunden(AsyncWebServerRequest *request) {
    Serial.println("Get handleZielRunden");

    // Verhindere Modus-Wechsel während Rennen läuft
    if (!raceStatus.paused) {
        Serial.println("Modus-Wechsel nicht möglich - Rennen läuft!");
        request->send(400, "text/plane", "Rennen läuft - erst stoppen!");
        return;
    }

    // Verhindere Modus-Wechsel auch während Pause wenn bereits ein Modus aktiv ist
    if (raceStatus.targetTime > 0 || raceStatus.targetLaps > 0) {
        Serial.println("Modus-Wechsel nicht möglich - erst Stop-Button drücken!");
        request->send(400, "text/plane", "Erst Stop-Button drücken!");
        return;
    }

    // Lese Rundenanzahl aus Parameter (Standard: 20)
    int runden = 20;
    if (request->hasParam("runden")) {
        runden = request->getParam("runden")->value().toInt();
        // Validierung
        if (runden < 1 || runden > 999) {
            Serial.println("Ungültige Rundenanzahl: " + String(runden));
            request->send(400, "text/plane", "Rundenanzahl muss zwischen 1 und 999 liegen!");
            return;
        }
    }

    // Modus-Wechsel nur nach vollständigem Reset (Training-Modus)
    raceStatus.targetLaps = runden;
    raceStatus.targetTime = 0;
    raceStatus.startTime = 0;
    raceStatus.runTime = 0;

    Serial.println("Modus gewechselt zu: " + String(runden) + " Runden");
    request->send(200, "text/plane", "play_circle");
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleZielMinuten(AsyncWebServerRequest *request) {
    Serial.println("Get handleZielMinuten");

    // Verhindere Modus-Wechsel während Rennen läuft
    if (!raceStatus.paused) {
        Serial.println("Modus-Wechsel nicht möglich - Rennen läuft!");
        request->send(400, "text/plane", "Rennen läuft - erst stoppen!");
        return;
    }

    // Verhindere Modus-Wechsel auch während Pause wenn bereits ein Modus aktiv ist
    if (raceStatus.targetTime > 0 || raceStatus.targetLaps > 0) {
        Serial.println("Modus-Wechsel nicht möglich - erst Stop-Button drücken!");
        request->send(400, "text/plane", "Erst Stop-Button drücken!");
        return;
    }

    // Lese Minutenanzahl aus Parameter (Standard: 5)
    int minuten = 5;
    if (request->hasParam("minuten")) {
        minuten = request->getParam("minuten")->value().toInt();
        // Validierung
        if (minuten < 1 || minuten > 999) {
            Serial.println("Ungültige Minutenanzahl: " + String(minuten));
            request->send(400, "text/plane", "Minutenanzahl muss zwischen 1 und 999 liegen!");
            return;
        }
    }

    // Modus-Wechsel nur nach vollständigem Reset (Training-Modus)
    raceStatus.targetLaps = 0;
    raceStatus.targetTime = minuten * 60 * 1000; // Minuten zu Millisekunden
    raceStatus.startTime = 0;
    raceStatus.runTime = 0;

    Serial.println("Modus gewechselt zu: " + String(minuten) + " Minuten");
    request->send(200, "text/plane", "play_circle");
}

//////////////////////////////////////////////////////////////////////////////////////////

void handlePlayPause(AsyncWebServerRequest *request) {
    Serial.println("Get handlePlayPause");

    if (!raceStatus.paused) {
        raceStatus.paused = true;
        request->send(200, "text/plane", "play_circle");
    } else {
        raceStatus.startTime = millis();
        raceStatus.paused = false;
        request->send(200, "text/plane", "pause_circle");
    }
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleGetData(AsyncWebServerRequest *request) {
    Serial.println("Get data");
    jsonDocument.clear();

    String message = getTimeString(raceStatus.runTime);
    String modus = "Training";

    if (!raceStatus.paused) {
        raceStatus.runTime += (millis() - raceStatus.startTime);
        raceStatus.startTime = millis();
        message = getTimeString(raceStatus.runTime);
    }

    // Zeitrennen-Logik
    if (raceStatus.targetTime > 0) {
        // Berechne verbleibende Zeit (Countdown)
        unsigned long remainingTime = 0;
        if (raceStatus.runTime < raceStatus.targetTime) {
            remainingTime = raceStatus.targetTime - raceStatus.runTime;
        }
        message = getTimeString(remainingTime); // Countdown statt Hochzählen
        modus = getTimeString(raceStatus.targetTime);

        if (raceStatus.runTime >= raceStatus.targetTime) {
            raceStatus.paused = true;
            raceStatus.raceFinished = true;
            if (lane1.lapCount > lane2.lapCount) {
                message = "((: the winner is " + lane1.driverName + " :))";
            } else {
                message = "((: the winner is " + lane2.driverName + " :))";
            }
            Serial.println("Zielzeit erreicht!");
        }
    }

    // Rundenrennen-Logik
    if (raceStatus.targetLaps > 0) {
        message = getTimeString(raceStatus.runTime);
        modus = String(raceStatus.targetLaps) + " Runden";

        // Prüfe ob eine Lane die Zielrunden erreicht hat (Gewinner)
        if ((unsigned long)lane1.lapCount >= raceStatus.targetLaps) {
            raceStatus.paused = true;
            raceStatus.raceFinished = true;
            message = "((: the winner is " + lane1.driverName + " :))";
            Serial.println("Lane 1 hat die Zielrunden erreicht!");
        }
        else if ((unsigned long)lane2.lapCount >= raceStatus.targetLaps) {
            raceStatus.paused = true;
            raceStatus.raceFinished = true;
            message = "((: the winner is " + lane2.driverName + " :))";
            Serial.println("Lane 2 hat die Zielrunden erreicht!");
        }
    }

    // Lane 1 Daten
    JsonObject jsonLane1 = jsonDocument.createNestedObject("Lane_1");
    jsonLane1["modus"] = modus;
    jsonLane1["message"] = message;
    jsonLane1["paused"] = raceStatus.paused;
    jsonLane1["raceFinished"] = raceStatus.raceFinished;
    jsonLane1["newFastestLap"] = lane1.newFastestLap;
    jsonLane1["newLapRecorded"] = lane1.newLapRecorded;
    jsonLane1["fahrer"] = lane1.driverName;
    jsonLane1["lap_count"] = lane1.lapCount;
    jsonLane1["total_time"] = getTimeString(lane1.totalTime);
    jsonLane1["fast_lap"] = getSecString(lane1.fastestLap);
    jsonLane1["last_lap"] = getSecString(lane1.laps[0]);
    jsonLane1["average_lap"] = getSecString(lane1.averageLap);

    jsonLane1["lap_part_0"] = getSecString(lane1.lapParts[0]);
    jsonLane1["lap_part_1"] = getSecString(lane1.lapParts[1]);
    jsonLane1["lap_part_2"] = getSecString(lane1.lapParts[2]);

    // Rundendifferenz für Rückstandsanzeige
    int lapGap1 = lane2.lapCount - lane1.lapCount;
    jsonLane1["lap_gap"] = (lapGap1 > 0) ? lapGap1 : 0;

    for (int i = 0; i < 15; i++) {
        jsonLane1["lap" + String(i)] = getSecString(lane1.laps[i]);
    }

    // Lane 2 Daten
    JsonObject jsonLane2 = jsonDocument.createNestedObject("Lane_2");
    jsonLane2["newFastestLap"] = lane2.newFastestLap;
    jsonLane2["newLapRecorded"] = lane2.newLapRecorded;
    jsonLane2["fahrer"] = lane2.driverName;
    jsonLane2["lap_count"] = lane2.lapCount;
    jsonLane2["total_time"] = getTimeString(lane2.totalTime);
    jsonLane2["fast_lap"] = getSecString(lane2.fastestLap);
    jsonLane2["last_lap"] = getSecString(lane2.laps[0]);
    jsonLane2["average_lap"] = getSecString(lane2.averageLap);

    jsonLane2["lap_part_0"] = getSecString(lane2.lapParts[0]);
    jsonLane2["lap_part_1"] = getSecString(lane2.lapParts[1]);
    jsonLane2["lap_part_2"] = getSecString(lane2.lapParts[2]);

    // Rundendifferenz für Rückstandsanzeige
    int lapGap2 = lane1.lapCount - lane2.lapCount;
    jsonLane2["lap_gap"] = (lapGap2 > 0) ? lapGap2 : 0;

    for (int i = 0; i < 15; i++) {
        jsonLane2["lap" + String(i)] = getSecString(lane2.laps[i]);
    }

    serializeJsonPretty(jsonDocument, buffer);
    request->send(200, "application/json", buffer);

    // Flags zurücksetzen nach dem Senden
    lane1.newFastestLap = false;
    lane2.newFastestLap = false;
    lane1.newLapRecorded = false;
    lane2.newLapRecorded = false;
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleLed(AsyncWebServerRequest *request) {
    Serial.println("handleLed");
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
    request->send(200, "text/html", "LED toggled");
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleFahrer(AsyncWebServerRequest *request) {
    Serial.println("handleFahrer");
    Serial.println(request->arg("fahrer1"));
    Serial.println(request->arg("fahrer2"));

    lane1.driverName = request->arg("fahrer1");
    lane2.driverName = request->arg("fahrer2");

    jsonDocument.clear();
    JsonObject fahrer = jsonDocument.createNestedObject("Fahrer");
    fahrer["name1"] = lane1.driverName;
    fahrer["name2"] = lane2.driverName;

    serializeJsonPretty(jsonDocument, buffer);
    request->send(200, "application/json", buffer);
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleSwaggerJson(AsyncWebServerRequest *request) {
    request->send(200, "application/json", SWAGGER_JSON);
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleSwaggerUI(AsyncWebServerRequest *request) {
    request->send(200, "text/html", SWAGGER_UI);
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleFavicon(AsyncWebServerRequest *request) {
    request->send_P(200, "image/svg+xml", FAVICON_SVG);
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleBackground(AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse_P(200, "image/jpeg", BG_IMAGE_JPG, BG_IMAGE_JPG_LEN);
    // Browser soll das Bild cachen - bei neuem Bild die Version (?v=) im CSS erhöhen
    response->addHeader("Cache-Control", "public, max-age=31536000");
    request->send(response);
}

//////////////////////////////////////////////////////////////////////////////////////////
// WiFi Konfigurations-Handler
//////////////////////////////////////////////////////////////////////////////////////////

void handleWiFiConfig(AsyncWebServerRequest *request) {
    Serial.println("WiFi Config Page angefordert");
    request->send_P(200, "text/html", WIFI_CONFIG_PAGE);
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleWiFiScan(AsyncWebServerRequest *request) {
    Serial.println("WiFi Scan angefordert");

    // Prüfe den aktuellen Scan-Status
    int n = WiFi.scanComplete();

    if (n == -2) {
        // Kein Scan läuft, starte einen neuen
        Serial.println("Starte neuen WiFi Scan...");
        WiFi.scanNetworks(true, true); // async=true, show_hidden=true

        jsonDocument.clear();
        jsonDocument["status"] = "scanning";
        jsonDocument["message"] = "Scan läuft...";

    } else if (n == -1) {
        // Scan läuft noch
        Serial.println("Scan läuft bereits...");
        jsonDocument.clear();
        jsonDocument["status"] = "scanning";
        jsonDocument["message"] = "Scan in Bearbeitung...";

    } else if (n == 0) {
        // Scan fertig, aber keine Netzwerke gefunden
        Serial.println("Scan abgeschlossen. Keine Netzwerke gefunden");
        jsonDocument.clear();
        jsonDocument["status"] = "complete";
        jsonDocument.createNestedArray("networks"); // Leeres Array für keine Netzwerke
        WiFi.scanDelete();

    } else {
        // Scan fertig mit Ergebnissen
        Serial.printf("Scan abgeschlossen. %d Netzwerke gefunden\n", n);

        jsonDocument.clear();
        jsonDocument["status"] = "complete";
        JsonArray networks = jsonDocument.createNestedArray("networks");

        for (int i = 0; i < n; i++) {
            String ssid = WiFi.SSID(i);
            // Überspringe leere SSIDs (versteckte Netzwerke)
            if (ssid.length() == 0) {
                continue;
            }

            JsonObject network = networks.createNestedObject();
            network["ssid"] = ssid;
            network["rssi"] = WiFi.RSSI(i);
            network["encryption"] = (WiFi.encryptionType(i) ==
#ifdef ESP32
                WIFI_AUTH_OPEN
#else
                ENC_TYPE_NONE
#endif
                ) ? "open" : "secured";
        }

        // Scan-Ergebnisse löschen um Speicher freizugeben
        WiFi.scanDelete();
    }

    serializeJson(jsonDocument, buffer);

    // Response mit CORS Header senden
    AsyncWebServerResponse *response = request->beginResponse(200, "application/json", buffer);
    response->addHeader("Access-Control-Allow-Origin", "*");
    request->send(response);
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleWiFiSave(AsyncWebServerRequest *request) {
    Serial.println("WiFi Save angefordert");

    // CORS Headers für alle Responses
    AsyncWebServerResponse *response;

    if (!request->hasParam("ssid", true) || !request->hasParam("password", true)) {
        jsonDocument.clear();
        jsonDocument["success"] = false;
        jsonDocument["message"] = "SSID und Passwort erforderlich";
        serializeJson(jsonDocument, buffer);

        response = request->beginResponse(400, "application/json", buffer);
        response->addHeader("Access-Control-Allow-Origin", "*");
        request->send(response);
        return;
    }

    String ssid = request->getParam("ssid", true)->value();
    String password = request->getParam("password", true)->value();

    Serial.printf("Versuche Verbindung zu: %s\n", ssid.c_str());

    // Konfiguration speichern
    saveWiFiConfig(ssid, password);

    // Versuche zu verbinden (mit kürzerem Timeout für besseres Feedback)
    bool connected = tryConnectWiFi(ssid.c_str(), password.c_str(), 10);

    jsonDocument.clear();
    jsonDocument["success"] = connected;

    if (connected) {
        jsonDocument["message"] = "Erfolgreich verbunden";
        jsonDocument["ip"] = WiFi.localIP().toString();
        jsonDocument["ssid"] = WiFi.SSID();
        Serial.println("WiFi erfolgreich verbunden!");
    } else {
        jsonDocument["message"] = "Verbindung fehlgeschlagen - Bitte Passwort prüfen";
        Serial.println("WiFi Verbindung fehlgeschlagen!");
    }

    serializeJson(jsonDocument, buffer);
    response = request->beginResponse(200, "application/json", buffer);
    response->addHeader("Access-Control-Allow-Origin", "*");
    request->send(response);

    if (connected) {
        // Neustart nach erfolgreicher Verbindung (nach 2 Sekunden)
        Serial.println("Starte in 2 Sekunden neu...");
        delay(2000);
        ESP.restart();
    }
}

//////////////////////////////////////////////////////////////////////////////////////////

void handleWiFiStatus(AsyncWebServerRequest *request) {
    jsonDocument.clear();

    bool isConnected = (WiFi.status() == WL_CONNECTED);

    jsonDocument["connected"] = isConnected;
    jsonDocument["mode"] = WiFi.getMode() == WIFI_AP ? "AP" : (WiFi.getMode() == WIFI_STA ? "STA" : "AP_STA");

    if (isConnected) {
        jsonDocument["ssid"] = WiFi.SSID();
        jsonDocument["ip"] = WiFi.localIP().toString();
        jsonDocument["rssi"] = WiFi.RSSI();
        jsonDocument["channel"] = WiFi.channel();
    } else {
        jsonDocument["ssid"] = "";
        jsonDocument["ip"] = "";
        jsonDocument["rssi"] = 0;
    }

    // AP Info hinzufügen wenn im AP-Modus
    if (WiFi.getMode() == WIFI_AP || WiFi.getMode() == WIFI_AP_STA) {
        jsonDocument["ap_ip"] = WiFi.softAPIP().toString();
        jsonDocument["ap_ssid"] = "Rundenzaehler-Setup";
    }

    serializeJson(jsonDocument, buffer);

    AsyncWebServerResponse *response = request->beginResponse(200, "application/json", buffer);
    response->addHeader("Access-Control-Allow-Origin", "*");
    request->send(response);
}

//////////////////////////////////////////////////////////////////////////////////////////

bool tryConnectWiFi(const char* ssid, const char* password, int timeout_s) {
    Serial.printf("Verbinde mit WiFi: %s\n", ssid);

    WiFi.disconnect();
    delay(100);
    WiFi.setAutoReconnect(true);
    WiFi.begin(ssid, password);

    int attempts = 0;
    int maxAttempts = timeout_s * 2; // 500ms pro Versuch

    while (WiFi.status() != WL_CONNECTED && attempts < maxAttempts) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("WiFi verbunden!");
        Serial.print("IP Adresse: ");
        Serial.println(WiFi.localIP());
        return true;
    } else {
        Serial.println("WiFi Verbindung fehlgeschlagen!");
        // Hintergrund-Verbindungsversuche stoppen - sonst wechselt der STA ständig den
        // Kanal (Scan) und ESP-NOW Pakete gehen verloren
        WiFi.setAutoReconnect(false);
        WiFi.disconnect();
        return false;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////

void startConfigPortal() {
    Serial.println("Starte Config Portal...");

    // Keine Hintergrund-Verbindungsversuche im Setup-Portal, damit der Kanal
    // für ESP-NOW fest bleibt
    WiFi.setAutoReconnect(false);
    WiFi.disconnect();

    // AP-Modus starten
    WiFi.mode(WIFI_AP_STA);
    WiFi.softAP("Rundenzaehler-Setup", "12345678");

    IPAddress IP = WiFi.softAPIP();
    Serial.print("AP IP Adresse: ");
    Serial.println(IP);
    Serial.println("Verbinde dich mit dem WiFi 'Rundenzaehler-Setup'");
    Serial.println("Passwort: 12345678");
    Serial.println("Dann öffne http://192.168.4.1/wifi/config");
}

//////////////////////////////////////////////////////////////////////////////////////////

void initWebServer() {
    server.on("/", handleRoot);
    server.on("/favicon.svg", handleFavicon);
    server.on("/favicon.ico", handleFavicon);  // Fallback für Browser, die .ico erwarten
    server.on("/bg.jpg", handleBackground);
    server.on("/data", handleGetData);
    server.on("/led", handleLed);
    server.on("/reset", handleResetLanes);
    server.on("/playpause", handlePlayPause);
    server.on("/zielrunden", handleZielRunden);
    server.on("/zielminuten", handleZielMinuten);
    server.on("/fahrer", handleFahrer);
    server.on("/swagger.json", handleSwaggerJson);
    server.on("/swaggerUI", handleSwaggerUI);

    // WiFi Konfiguration
    server.on("/wifi/config", handleWiFiConfig);
    server.on("/wifi/scan", handleWiFiScan);
    server.on("/wifi/save", HTTP_POST, handleWiFiSave);
    server.on("/wifi/status", handleWiFiStatus);

    server.begin();
    Serial.println("Server listening");
}
