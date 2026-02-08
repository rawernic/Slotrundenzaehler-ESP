# WiFi Debug Guide - Serial Monitor Ausgabe verstehen

## Serial Monitor öffnen

PlatformIO:
```bash
pio device monitor -e esp12e -b 115200
```

Oder in VSCode/CLion: Serial Monitor öffnen und 115200 Baud einstellen.

## Erfolgreiche WiFi-Verbindung

```
=== WiFi Verbindung starten ===
Gespeicherte WiFi-Daten gefunden: MeinWLAN
Verbinde mit WiFi: MeinWLAN
..........
✓ WiFi erfolgreich verbunden
IP Adresse: 192.168.1.100
Wi-Fi Channel: 6
MAC Address: XX:XX:XX:XX:XX:XX
mDNS gestartet: http://rundenzaehler.local
Server listening
```

**→ Alles OK!** Der ESP ist verbunden und erreichbar.

---

## Config Portal Modus

```
=== WiFi Verbindung starten ===
ℹ Keine gespeicherten WiFi-Daten gefunden
Versuche Verbindung mit Standard-Credentials...
Verbinde mit WiFi: DW-Network II 2,4GHZ
....................
⚠ Keine WiFi-Verbindung möglich!
→ Starte Konfigurations-Portal
Starte Config Portal...
AP IP Adresse: 192.168.4.1
Verbinde dich mit dem WiFi 'Rundenzaehler-Setup'
Passwort: 12345678
Dann öffne http://192.168.4.1/wifi/config
Server listening
```

**→ ESP wartet auf Konfiguration**
1. Mit `Rundenzaehler-Setup` verbinden
2. Browser öffnen: `http://192.168.4.1/wifi/config`

---

## WiFi-Scan Ausgabe

```
WiFi Config Page angefordert
WiFi Scan angefordert
Starte neuen WiFi Scan...
WiFi Scan angefordert
Scan abgeschlossen. 5 Netzwerke gefunden
```

**→ Scan erfolgreich**, Netzwerke sollten im Browser angezeigt werden.

**Hinweis:** Der Scan läuft jetzt asynchron. Der ESP antwortet sofort mit "scanning" Status, 
und der Browser fragt mehrmals nach bis die Ergebnisse vorliegen.

Wenn nur "Keine Netzwerke gefunden":
- ESP-Antenne evtl. zu weit vom Router entfernt
- 2.4 GHz Band des Routers prüfen
- Nochmal scannen

---

## WiFi-Save (Speichern & Verbinden)

### Erfolgreicher Connect:
```
WiFi Save angefordert
Versuche Verbindung zu: MeinWLAN
Verbinde mit WiFi: MeinWLAN
..........
WiFi verbunden!
IP Adresse: 192.168.1.100
WiFi-Konfiguration gespeichert:
SSID: MeinWLAN
WiFi erfolgreich verbunden!
Starte in 2 Sekunden neu...
```

**→ Perfekt!** ESP hat sich verbunden und startet neu.

### Fehlgeschlagener Connect:
```
WiFi Save angefordert
Versuche Verbindung zu: MeinWLAN
Verbinde mit WiFi: MeinWLAN
....................
WiFi Verbindung fehlgeschlagen!
```

**→ Verbindung fehlgeschlagen**

Mögliche Ursachen:
- ❌ Falsches Passwort
- ❌ SSID falsch geschrieben
- ❌ Router zu weit entfernt
- ❌ 5 GHz statt 2.4 GHz (ESP unterstützt nur 2.4 GHz!)
- ❌ Router-Problem (MAC-Filter, maximale Clients erreicht)

---

## ESP-NOW Ausgabe

```
Initialisiere ESP-NOW...
ESP-NOW erfolgreich initialisiert
```

**→ ESP-NOW funktioniert** für Satelliten-Kommunikation.

---

## Häufige Fehler und Lösungen

### "Waiting to connect..." ohne Ende

```
Verbinde mit WiFi: MeinWLAN
Waiting to connect...
Waiting to connect...
Waiting to connect...
[...geht ewig so weiter...]
```

**Problem:** ESP findet das Netzwerk nicht oder Passwort falsch.

**Lösung:**
1. ESP neu starten (Reset-Button oder Strom trennen)
2. Config Portal sollte sich öffnen
3. SSID und Passwort nochmal genau prüfen
4. Sicherstellen, dass Router 2.4 GHz sendet

---

### "ESP-NOW Init fehlgeschlagen!"

```
Initialisiere ESP-NOW...
ESP-NOW Init fehlgeschlagen!
```

**Problem:** ESP-NOW konnte nicht initialisiert werden.

**Lösung:**
- Meist unkritisch für WiFi-Betrieb
- Tritt auf, wenn WiFi nicht im richtigen Modus ist
- Nach WiFi-Connect sollte es funktionieren
- Wenn Satelliten genutzt werden: ESP neu starten

---

### Kein Output im Serial Monitor

**Prüfen:**
1. ✅ Richtige Baud-Rate: **115200**
2. ✅ Richtiger COM-Port ausgewählt
3. ✅ USB-Kabel unterstützt Daten (nicht nur Laden)
4. ✅ ESP hat Strom (LED leuchtet?)
5. ✅ Nach Upload 2-3 Sekunden warten

---

## Nützliche Befehle

### WiFi-Config zurücksetzen per Serial Monitor

Füge temporär in `src/main.cpp` in die `setup()` Funktion ein:

```cpp
void setup() {
    Serial.begin(115200);
    Serial.println("\n\n=== SlotRundenzähler ESP8266 ===\n");
    
    // WiFi-Config zurücksetzen
    clearWiFiConfig();
    Serial.println("WiFi-Config gelöscht!");
    delay(2000);
    
    // ...restlicher setup code...
}
```

Dann flashen und ESP startet im Config Portal Modus.

**Danach wieder entfernen!**

---

## Debug-Output Levels

Im Code kannst du mehr Debug-Infos aktivieren:

In `platformio.ini` für mehr WiFi-Debug-Output:

```ini
build_flags = 
    -DDEBUG_ESP_WIFI
    -DDEBUG_ESP_HTTP_SERVER
```

Dann neu kompilieren und flashen.

---

## Typischer Startup-Flow (gesundes System)

```
=== SlotRundenzähler ESP8266 ===

=== WiFi Verbindung starten ===
Gespeicherte WiFi-Daten gefunden: MeinWLAN
Verbinde mit WiFi: MeinWLAN
..........

✓ WiFi erfolgreich verbunden
IP Adresse: 192.168.1.100
Wi-Fi Channel: 6
MAC Address: XX:XX:XX:XX:XX:XX
mDNS gestartet: http://rundenzaehler.local
Initialisiere ESP-NOW...
ESP-NOW erfolgreich initialisiert
Server listening

Setup abgeschlossen - Bereit zum Zählen!
```

**→ Alles perfekt! 🎉**

Das Gerät ist jetzt erreichbar unter:
- `http://192.168.1.100`
- `http://rundenzaehler.local`

---

Viel Erfolg beim Debugging! 🔧
